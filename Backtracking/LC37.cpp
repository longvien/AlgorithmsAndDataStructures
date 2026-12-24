#include <bits/stdc++.h>
using namespace std;
#define elif else if

class Solution {
public:
    void solver(vector<vector<char>>& board, bool& end) {
        bitset<10> canOff;
        int nCan = INT_MAX, br, bc;
        bool fmCan = false;

        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') {
                    bitset<10> can("1111111110");
                    int mCan = 9;
                    for (int i = 0; i < 9; i++) {
                        if (board[r][i]!='.'&&can[board[r][i]-'0']) {mCan--; can[board[r][i]-'0'] = false;}
                        if (board[i][c]!='.'&&can[board[i][c]-'0']) {mCan--; can[board[i][c]-'0'] = false;}
                    }
                    int boxr, boxc;
                    if (0 <= r && r <= 2) { boxr = 2;}
                    elif (3 <= r && r <= 5) {boxr = 5;}
                    elif (6 <= r && r <= 8) {boxr = 8;}
                    if (0 <= c && c <= 2) {boxc = 2;}
                    elif (3 <= c && c <= 5) {boxc = 5;}
                    elif (6 <= c && c <= 8) {boxc = 8;}
                    for (int i = boxr-2; i < boxr+1; i++) {
                        for (int j = boxc-2; j < boxc+1; j++) {
                            if (board[i][j] != '.' && can[board[i][j]-'0']) {can[board[i][j]-'0'] = false; mCan--;}
                        }
                    }
                    if (mCan == 0) return;
                    if (mCan < nCan) {
                        nCan = mCan;
                        br = r;
                        bc = c;
                        canOff = can;
                        if (mCan==1) {
                            fmCan = true;
                            break;
                        }
                    }
                }
            }
            if (fmCan) break;
        }
        if (nCan==INT_MAX) {end = true; return;}
        for (int i = 1; i < 10 ; i++) {
            if (canOff[i]) {
                board[br][bc] = static_cast<char>(i + '0');
                solver(board, end);
                if (end) return;
                board[br][bc] = '.';
            }
        }
    }
    void solveSudoku(vector<vector<char>>& board) {
        bool end = false;
        solver(board, end);
    }
};

signed main() {
    Solution n;
    vector<vector<char>> in = {{'5', '3', '.', '.', '7', '.', '.', '.', '.'}, {'6', '.', '.', '1', '9', '5', '.', '.', '.'}, {'.', '9', '8', '.', '.', '.', '.', '6', '.'}, {'8', '.', '.', '.', '6', '.', '.', '.', '3'}, {'4', '.', '.', '8', '.', '3', '.', '.', '1'}, {'7', '.', '.', '.', '2', '.', '.', '.', '6'}, {'.', '6', '.', '.', '.', '.', '2', '8', '.'}, {'.', '.', '.', '4', '1', '9', '.', '.', '5'}, {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};
    n.solveSudoku(in);
    for (auto& i : in) {
        for (auto& j : i) {
            cout << j << " ";
        }
        cout << "\n";
    }
    return 0;
}

// Sudoku Solver using Minimun Remaining Value (Heuristic)