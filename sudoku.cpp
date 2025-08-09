#include <bits/stdc++.h>
using namespace std;

#define fast_io ios::sync_with_stdio(false); cin.tie(nullptr);

int main() {
    fast_io
    vector<vector<int>> sudoku = {
        {1, 5, 0, 0, 0, 0, 0, 0, 2},
        {0, 4, 0, 8, 0, 0, 1, 5, 0},
        {0, 0, 0, 0, 5, 0, 0, 0, 7},
        {3, 0, 0, 0, 6, 0, 5, 4, 0},
        {0, 0, 6, 2, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 0},
        {0, 8, 0, 0, 0, 9, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1},
        {4, 0, 0, 0, 2, 0, 3, 6, 0}
    };
    vector<vector<vector<int>>> solutions;
    auto check = [&sudoku](int i, int j) {
        for (int x = 0; x < 9; x++) {
            if (x == j) continue;
            if (sudoku[i][x] == sudoku[i][j]) return false;
        }
        for (int y = 0; y < 9; y++) {
            if (y == i) continue;
            if (sudoku[y][j] == sudoku[i][j]) return false;
        }
        int c = j / 3 * 3, r = i / 3 * 3;
        for (int y = r; y < r + 3; y++) {
            for (int x = c; x < c + 3; x++) {
                if (i == y && j == x) continue;
                if (sudoku[y][x] == sudoku[i][j]) return false;
            }
        }
        return true;
    };
    auto solve = [&](auto &&self) -> void {
        bool solved = true;
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (sudoku[i][j] == 0) {
                    solved = false;
                    for (int k = 1; k <= 9; k++) {
                        sudoku[i][j] = k;
                        if (!check(i, j)) {
                            continue;
                        }
                        self(self);
                    }
                    sudoku[i][j] = 0;
                    return;
                }
            }
        }
        if (solved) {
            solutions.push_back(sudoku);
        }
    };
    solve(solve);
    cout << "Valid Solutions: " << solutions.size() << "\n\n";
    for (int k = 1; k <= solutions.size(); k++) {
        cout << "Solution #" << k << '\n';
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                cout << solutions[k - 1][i][j] << ' ';
            }
            cout << '\n';
        }
        cout << '\n';
    } 
    return 0;
}
