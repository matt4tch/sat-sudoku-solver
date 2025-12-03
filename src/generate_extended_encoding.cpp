#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

// Encode (row i, column j, digit k) with 1 <= i,j,k <= 9
int encode(int i, int j, int k) {
  return 81 * (i - 1) + 9 * (j - 1) + (k - 1) + 1;
}

int main() {
  ofstream out("cnf/extended_sudoku.cnf");
  if (!out) {
    cerr << "Error: could not open cnf/extended_sudoku.cnf for writing\n";
    return 1;
  }

  //
  // MINIMAL ENCODING
  //

  // 1) At least one number in each cell:
  for (int x = 1; x <= 9; ++x) {
    for (int y = 1; y <= 9; ++y) {
      for (int z = 1; z <= 9; ++z) {
        out << encode(x, y, z) << ' ';
      }
      out << "0\n";
    }
  }

  // 2) Each number appears at most once in each row:
  for (int y = 1; y <= 9; ++y) {
    for (int z = 1; z <= 9; ++z) {
      for (int x1 = 1; x1 <= 8; ++x1) {
        for (int x2 = x1 + 1; x2 <= 9; ++x2) {
          out << -encode(x1, y, z) << ' ' << -encode(x2, y, z) << " 0\n";
        }
      }
    }
  }

  // 3) Each number appears at most once in each column:
  for (int x = 1; x <= 9; ++x) {
    for (int z = 1; z <= 9; ++z) {
      for (int y1 = 1; y1 <= 8; ++y1) {
        for (int y2 = y1 + 1; y2 <= 9; ++y2) {
          out << -encode(x, y1, z) << ' ' << -encode(x, y2, z) << " 0\n";
        }
      }
    }
  }

  // 4) Each number appears at most once in each 3x3 sub-grid:
  // for each block (br,bc) and digit z, all unordered pairs of cells in the
  // block.
  for (int br = 0; br < 3; ++br) {
    for (int bc = 0; bc < 3; ++bc) {
      vector<pair<int, int>> cells;
      cells.reserve(9);
      for (int dx = 0; dx < 3; ++dx) {
        for (int dy = 0; dy < 3; ++dy) {
          int x = 3 * br + 1 + dx;
          int y = 3 * bc + 1 + dy;
          cells.emplace_back(x, y);
        }
      }

      for (int z = 1; z <= 9; ++z) {
        for (int a = 0; a < 9; ++a) {
          for (int b = a + 1; b < 9; ++b) {
            int x1 = cells[a].first;
            int y1 = cells[a].second;
            int x2 = cells[b].first;
            int y2 = cells[b].second;
            out << -encode(x1, y1, z) << ' ' << -encode(x2, y2, z) << " 0\n";
          }
        }
      }
    }
  }

  //
  // EXTENDED ENCODING (ADDITIONAL CONSTRAINTS)
  //

  // 5) At most one number in each cell:
  for (int x = 1; x <= 9; ++x) {
    for (int y = 1; y <= 9; ++y) {
      for (int z1 = 1; z1 <= 8; ++z1) {
        for (int z2 = z1 + 1; z2 <= 9; ++z2) {
          out << -encode(x, y, z1) << ' ' << -encode(x, y, z2) << " 0\n";
        }
      }
    }
  }

  // 6) Each number appears at least once in each row:
  for (int y = 1; y <= 9; ++y) {
    for (int z = 1; z <= 9; ++z) {
      for (int x = 1; x <= 9; ++x) {
        out << encode(x, y, z) << ' ';
      }
      out << "0\n";
    }
  }

  // 7) Each number appears at least once in each column:
  for (int x = 1; x <= 9; ++x) {
    for (int z = 1; z <= 9; ++z) {
      for (int y = 1; y <= 9; ++y) {
        out << encode(x, y, z) << ' ';
      }
      out << "0\n";
    }
  }

  // 8) Each number appears at least once in each 3x3 sub-grid:
  for (int z = 1; z <= 9; ++z) {
    for (int bi = 0; bi < 3; ++bi) {
      for (int bj = 0; bj < 3; ++bj) {
        for (int dx = 1; dx <= 3; ++dx) {
          for (int dy = 1; dy <= 3; ++dy) {
            int x = 3 * bi + dx;
            int y = 3 * bj + dy;
            out << encode(x, y, z) << ' ';
          }
        }
        out << "0\n";
      }
    }
  }

  out.close();
  return 0;
}
