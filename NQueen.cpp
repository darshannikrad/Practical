#include <iostream>
#include <vector>
using namespace std;

class NQueens {
    int n;
    vector<vector<int>> board;
    int btChecks = 0;
    int bbChecks = 0;

    // Backtracking Safety Check
    bool isSafeBT(int rows, int cols) {

        // Check column
        for (int i = 0; i < rows; i++) {
            btChecks++;
            if (board[i][cols] == 1) {
                return false;
            }
        }

        // Check upper left diagonal
        for (int i = rows, j = cols; i >= 0 && j >= 0; i--, j--) {
            btChecks++;
            if (board[i][j] == 1) {
                return false;
            }
        }

        // Check upper right diagonal
        for (int i = rows, j = cols; i >= 0 && j < n; i--, j++) {
            btChecks++;
            if (board[i][j] == 1) {
                return false;
            }
        }

        return true;
    }

    // Solve using Backtracking
    bool solveByBt(int row) {
        if (row == n)
            return true;

        for (int col = 0; col < n; col++) {

            if (isSafeBT(row, col)) {

                board[row][col] = 1;

                if (solveByBt(row + 1))
                    return true;

                board[row][col] = 0;
            }
        }

        return false;
    }

    // Branch and Bound arrays
    vector<bool> colUsed, diag1Used, diag2Used;

    // Solve using Branch & Bound
    bool solveByBB(int row) {

        if (row == n)
            return true;

        for (int col = 0; col < n; col++) {

            bbChecks++;

            if (!colUsed[col] &&
                !diag1Used[row - col + n - 1] &&
                !diag2Used[row + col]) {

                board[row][col] = 1;

                colUsed[col] = true;
                diag1Used[row - col + n - 1] = true;
                diag2Used[row + col] = true;

                if (solveByBB(row + 1))
                    return true;

                // Backtrack
                board[row][col] = 0;
                colUsed[col] = false;
                diag1Used[row - col + n - 1] = false;
                diag2Used[row + col] = false;
            }
        }

        return false;
    }

public:

    void input() {
        cout << "Enter no.of queens: ";
        cin >> n;

        board.resize(n, vector<int>(n, 0));

        colUsed.resize(n, false);
        diag1Used.resize(2 * n - 1, false);
        diag2Used.resize(2 * n - 1, false);
    }

    void display() {

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < n; j++) {

                if (board[i][j] == 1)
                    cout << "Q ";
                else
                    cout << ". ";
            }

            cout << endl;
        }
    }

    void BT() {

        if (solveByBt(0)) {

            cout << "\nSolution using Backtracking:\n";
            display();

            cout << "Safety Checks: " << btChecks << endl;
        }
        else {
            cout << "Solution doesn't exist.\n";
        }
    }

    void BB() {

        // Reset board before BB
        board.assign(n, vector<int>(n, 0));

        if (solveByBB(0)) {

            cout << "\nSolution using Branch & Bound:\n";
            display();

            cout << "Safety Checks: " << bbChecks << endl;
        }
        else {
            cout << "Solution doesn't exist.\n";
        }
    }
};

int main() {

    NQueens nq;

    nq.input();

    nq.BT();

    cout << endl;

    nq.BB();

    return 0;
}