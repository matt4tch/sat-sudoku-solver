#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Stats {
  long long restarts = 0;
  long long conflicts = 0;
  long long decisions = 0;
  long long propagations = 0;
  long long conflict_literals = 0;
  double cpu_time = 0.0;
};

static inline string ltrim(const string &s) {
  size_t i = 0;
  while (i < s.size() && isspace(static_cast<unsigned char>(s[i])))
    ++i;
  return s.substr(i);
}

static inline string rtrim(const string &s) {
  if (s.empty())
    return s;
  size_t i = s.size();
  while (i > 0 && isspace(static_cast<unsigned char>(s[i - 1])))
    --i;
  return s.substr(0, i);
}

static inline string trim(const string &s) { return rtrim(ltrim(s)); }

static long long parse_long_after_colon(const string &line) {
  size_t colon = line.find(':');
  if (colon == string::npos)
    return 0;
  size_t pos = colon + 1;
  while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos])))
    ++pos;
  size_t end = pos;
  while (end < line.size() && isdigit(static_cast<unsigned char>(line[end])))
    ++end;
  if (end == pos)
    return 0;
  return stoll(line.substr(pos, end - pos));
}

static double parse_double_after_colon(const string &line) {
  size_t colon = line.find(':');
  if (colon == string::npos)
    return 0.0;
  size_t pos = colon + 1;
  while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos])))
    ++pos;
  size_t end = pos;
  while (end < line.size() &&
         (isdigit(static_cast<unsigned char>(line[end])) || line[end] == '.' ||
          line[end] == 'e' || line[end] == 'E' || line[end] == '+' ||
          line[end] == '-')) {
    ++end;
  }
  if (end == pos)
    return 0.0;
  return stod(line.substr(pos, end - pos));
}

bool parse_minisat_stats(const string &filename, Stats &out) {
  ifstream in(filename);
  if (!in) {
    cerr << "Could not open stats file: " << filename << "\n";
    return false;
  }

  string line;
  while (getline(in, line)) {
    string t = ltrim(line);
    if (t.rfind("restarts", 0) == 0) {
      out.restarts = parse_long_after_colon(t);
    } else if (t.rfind("conflicts", 0) == 0) {
      out.conflicts = parse_long_after_colon(t);
    } else if (t.rfind("decisions", 0) == 0) {
      out.decisions = parse_long_after_colon(t);
    } else if (t.rfind("propagations", 0) == 0) {
      out.propagations = parse_long_after_colon(t);
    } else if (t.rfind("conflict literals", 0) == 0) {
      out.conflict_literals = parse_long_after_colon(t);
    } else if (t.rfind("CPU time", 0) == 0) {
      out.cpu_time = parse_double_after_colon(t);
    }
  }
  return true;
}

int main(int argc, char **argv) {
  if (argc < 3) {
    cerr << "Usage: " << argv[0]
         << " <top95_inputs.txt> <path_to_encoder>\n";
    return 1;
  }

  string samplesFile = argv[1];
  string encoderPath = argv[2];

  ifstream in(samplesFile);
  if (!in) {
    cerr << "Could not open samples file: " << samplesFile << "\n";
    return 1;
  }

  vector<Stats> allStats;
  int gridIndex = 0;
  string lineRaw;

  while (getline(in, lineRaw)) {
    string line = trim(lineRaw);
    if (line.empty())
      continue; // skip blank lines
    if (line[0] == '#')
      continue; // allow comments

    // Each non-empty line is one puzzle: should be 81 chars of digits / '.'
    if (line.size() < 81) {
      cerr << "Skipping line (too short for a puzzle): \"" << line << "\"\n";
      continue;
    }

    ++gridIndex;

    // Cut into 9 rows of 9 characters for the encoder.
    vector<string> rows;
    rows.reserve(9);
    for (int r = 0; r < 9; ++r) {
      rows.push_back(line.substr(r * 9, 9));
    }

    // Temp file names
    string puzzleFile = "puzzle_" + to_string(gridIndex) + ".txt";
    string cnfFile = "puzzle_" + to_string(gridIndex) + ".cnf";
    string assignFile = "assign_" + to_string(gridIndex) + ".txt";
    string statFile = "stat_" + to_string(gridIndex) + ".txt";

    // Write puzzle file in the 9-line format expected by the encoder.
    {
      ofstream pout(puzzleFile);
      if (!pout) {
        cerr << "Could not write puzzle file: " << puzzleFile << "\n";
        return 1;
      }
      for (const auto &row : rows) {
        pout << row << '\n';
      }
    }

    // Run the selected encoder: encoder < puzzleFile > cnfFile
    {
      string cmd = encoderPath + " < " + puzzleFile + " > " + cnfFile;
      int ret = system(cmd.c_str());
      if (ret == -1) {
        cerr << "Failed to run encoder on grid " << gridIndex << "\n";
        // cleanup
        std::remove(puzzleFile.c_str());
        continue;
      }
    }

    // Run minisat: minisat cnfFile assignFile > statFile
    {
      string cmd = "minisat " + cnfFile + " " + assignFile + " > " + statFile;
      int ret = system(cmd.c_str());
      if (ret == -1) {
        cerr << "Failed to run minisat on grid " << gridIndex << "\n";
        // cleanup
        std::remove(puzzleFile.c_str());
        std::remove(cnfFile.c_str());
        continue;
      }
    }

    Stats st;
    if (!parse_minisat_stats(statFile, st)) {
      cerr << "Failed to parse stats for grid " << gridIndex << "\n";
      // cleanup and continue
      std::remove(puzzleFile.c_str());
      std::remove(cnfFile.c_str());
      std::remove(assignFile.c_str());
      std::remove(statFile.c_str());
      continue;
    }

    allStats.push_back(st);

    // Per-grid summary
    cout << "Puzzle " << setw(2) << setfill('0') << gridIndex
         << ": conflicts=" << st.conflicts << ", decisions=" << st.decisions
         << ", propagations=" << st.propagations << ", CPU=" << fixed
         << setprecision(6) << st.cpu_time << " s\n";

    // Cleanup temp files for this puzzle
    std::remove(puzzleFile.c_str());
    std::remove(cnfFile.c_str());
    std::remove(assignFile.c_str());
    std::remove(statFile.c_str());
  }

  if (allStats.empty()) {
    cerr << "No puzzles processed.\n";
    return 1;
  }

  // Aggregate stats
  Stats sum{}, worst{};
  worst = allStats[0];

  for (const auto &st : allStats) {
    sum.restarts += st.restarts;
    sum.conflicts += st.conflicts;
    sum.decisions += st.decisions;
    sum.propagations += st.propagations;
    sum.conflict_literals += st.conflict_literals;
    sum.cpu_time += st.cpu_time;

    worst.restarts = max(worst.restarts, st.restarts);
    worst.conflicts = max(worst.conflicts, st.conflicts);
    worst.decisions = max(worst.decisions, st.decisions);
    worst.propagations = max(worst.propagations, st.propagations);
    worst.conflict_literals =
        max(worst.conflict_literals, st.conflict_literals);
    worst.cpu_time = max(worst.cpu_time, st.cpu_time);
  }

  int n = static_cast<int>(allStats.size());

  cout << "\n=== Summary over " << n << " puzzles ===\n";
  cout << fixed << setprecision(6);

  auto print_metric = [n](const string &name, long long total,
                          long long worstVal) {
    double avg = static_cast<double>(total) / n;
    cout << name << ": avg = " << avg << ", worst = " << worstVal << "\n";
  };

  print_metric("restarts", sum.restarts, worst.restarts);
  print_metric("conflicts", sum.conflicts, worst.conflicts);
  print_metric("decisions", sum.decisions, worst.decisions);
  print_metric("propagations", sum.propagations, worst.propagations);
  print_metric("conflict_literals", sum.conflict_literals,
               worst.conflict_literals);

  cout << "CPU time (s): avg = " << (sum.cpu_time / n)
       << ", worst = " << worst.cpu_time << "\n";

  return 0;
}
