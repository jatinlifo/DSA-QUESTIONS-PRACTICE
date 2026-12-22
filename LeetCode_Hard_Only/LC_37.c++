// Write a program to solve a Sudoku puzzle by filling the empty cells.

// A sudoku solution must satisfy all of the following rules:

// Each of the digits 1-9 must occur exactly once in each row.
// Each of the digits 1-9 must occur exactly once in each column.
// Each of the digits 1-9 must occur exactly once in each of the 9 3x3 sub-boxes of the grid.
// The '.' character indicates empty cells.

 

// Example 1:


// Input: board = [["5","3",".",".","7",".",".",".","."],["6",".",".","1","9","5",".",".","."],[".","9","8",".",".",".",".","6","."],["8",".",".",".","6",".",".",".","3"],["4",".",".","8",".","3",".",".","1"],["7",".",".",".","2",".",".",".","6"],[".","6",".",".",".",".","2","8","."],[".",".",".","4","1","9",".",".","5"],[".",".",".",".","8",".",".","7","9"]]
// Output: [["5","3","4","6","7","8","9","1","2"],["6","7","2","1","9","5","3","4","8"],["1","9","8","3","4","2","5","6","7"],["8","5","9","7","6","1","4","2","3"],["4","2","6","8","5","3","7","9","1"],["7","1","3","9","2","4","8","5","6"],["9","6","1","5","3","7","2","8","4"],["2","8","7","4","1","9","6","3","5"],["3","4","5","2","8","6","1","7","9"]]
// Explanation: The input board is shown above and the only valid solution is shown below:


 

// Constraints:

// board.length == 9
// board[i].length == 9
// board[i][j] is a digit or '.'.
// It is guaranteed that the input board has only one solution.


#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:

    bool isSafe(int row, int col, char dig, vector<vector<char>>& board) {

        // check whole col
        for (int j = 0; j < 9; j++) {

            if (board[row][j] == dig) {
                return false;
            }
        }

        // check whoel row

        for (int i = 0; i < 9; i++) {

            if (board[i][col] == dig) {
                return false;
            }
        }


        // check sub-boxes

        int sr = (row / 3) * 3;
        int sc = (col / 3) * 3;

        for (int i = sr; i < sr+3; i++) {
            for (int j = sc; j < sc+3; j++) {

                if (board[i][j] == dig) {
                    return false;
                }
            }
        }

        return true;
    }
    
    bool solve(int row, int col, vector<vector<char>>& board) {

        if (row == 9) {
            return true;
        }

        int nextRow = row;
        int nextCol = col + 1;

        if (nextCol == 9) {
            nextCol = 0;
            nextRow++;
        }

        if (board[row][col] != '.') {
            return solve(nextRow, nextCol, board);
        }

        for (char dig = '1'; dig <= '9'; dig++) {

            if (isSafe(row, col, dig, board)) {
                
                board[row][col] = dig;

                if (solve(nextRow, nextCol, board)) {
                    return true;
                }

                board[row][col] = '.';
            }
        }

        return false;
    }

    void solveSudoku(vector<vector<char>>& board) {
        
        solve(0, 0, board);
    }
};

int main () {

    vector<vector<char>> board = {
    {'5', '3', '.', '.', '7', '.', '.', '.', '.'}, 
    {'6', '.', '.', '1', '9', '5', '.', '.', '.'}, 
    {'.', '9', '8', '.', '.', '.', '.', '6', '.'}, 
    {'8', '.', '.', '.', '6', '.', '.', '.', '3'}, 
    {'4', '.', '.', '8', '.', '3', '.', '.', '1'}, 
    {'7', '.', '.', '.', '2', '.', '.', '.', '6'}, 
    {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
    {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
    {'.', '.', '.', '.', '8', '.', '.', '7', '9'}
    };

    Solution obj;

    obj.solveSudoku(board);

    cout << "====================Before Sudoku Solver ============" << endl;
    for (int i = 0; i < 9; ++i) {

        for (int j = 0; j < 9; ++j) {

            cout << board[i][j] << " ";
        }

        cout << endl;
    }

    cout << "=====================After Sudoku Solver ================" << endl;
    
    for (int i = 0; i < 9; ++i) {

        for (int j = 0; j < 9; ++j) {

            cout << board[i][j] << " ";
        }

        cout << endl;
    }
    return 0;
}