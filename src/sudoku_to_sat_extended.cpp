#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

constexpr int kBaseClauseCount = 11988;
constexpr int kVariableCount = 729;
constexpr const char *kTemplatePath = "cnf/extended_sudoku.cnf";

int encode(int i, int j, int k) {
  return 81 * (i - 1) + 9 * (j - 1) + (k - 1) + 1;
}

int main() {
  int clauseCount = kBaseClauseCount;
  char v;
  string instanceClauses = "";

  // Add one unit clause for each given digit in the puzzle.
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      cin >> v;
      if ('1' <= v && v <= '9') {
        clauseCount++;
        int k = v - '0';
        instanceClauses += to_string(encode(i + 1, j + 1, k)) + " 0\n";
      }
    }
  }

  ifstream file(kTemplatePath);
  if (!file) {
    cerr << "Error opening " << kTemplatePath << endl;
    return 1;
  }

  stringstream buffer;
  buffer << file.rdbuf();
  string scnf = buffer.str();

  cout << "p cnf " << kVariableCount << " " << clauseCount << endl;
  cout << scnf;
  cout << instanceClauses;
}
