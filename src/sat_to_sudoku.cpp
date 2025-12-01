#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> decode(int n) {
  // Retrieve the (i,j,k) values that the n value is identified with
  return {(n - 1) / 81 + 1, (n - 1) % 81 / 9 + 1, (n - 1) % 9 + 1};
}

int main() {
  string r;
  vector<vector<int>> solution(9, vector<int>(9));
  cin >> r;
  // minisat outputs UNSAT if the (formula constructed by taking the
  // conjunction of the) clauses it receives is unsatisfiable
  // so we handle that possibility here
  if (r == "UNSAT") {
    cout << "UNSAT";
    return 1;
  }
  int v;
  // Iterate through the variables, looking for ones that are set to true
  // Semantics: v > 0 ==> for (i,j,k) <-- decode(v), cell (i,j) has value k
  while (cin >> v && v != 0) {
    if (v > 0) {
      vector<int> cell = decode(v);
      solution[cell[0] - 1][cell[1] - 1] = cell[2];
    }
  }
  // output a visual representation of the filled sudoku onto standard output
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      if (j == 3 || j == 6) {
        cout << " ";
      }
      cout << solution[i][j];
    }
    cout << endl;
  }
}
