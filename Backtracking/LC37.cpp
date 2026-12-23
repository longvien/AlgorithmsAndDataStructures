#include <bits/stdc++.h>
using namespace std;
#define elif else if

class Solution {
public:
    void helper(vector<vector<char>>& board, int r, int c, vector<bool> ch, int tV, bool& end) {
        unordered_set<int> vis;
        for (int i = 0; i < 9; i++) {
            if (board[r][i] != '.' && !vis.count(board[r][i]-'0')) {ch[board[r][i]-'0'] = false; tV--; vis.insert(board[r][i]-'0');}
            if (board[i][c] != '.' && !vis.count(board[i][c]-'0')) {ch[board[i][c]-'0'] = false; tV--; vis.insert(board[i][c]-'0');}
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
                if (board[i][j] != '.' && !vis.count(board[i][j]-'0')) {ch[board[i][j]-'0'] = false; tV--; vis.insert(board[i][j]-'0');}
            }
        }
        // ^ Mark possible choice left 
        
        if (tV==0) return;
        for (int i = 1; i < 10; i++) { 
            bool npos = false;
            if (ch[i]) {
                board[r][c] = static_cast<char>(i + '0');
                for (int j = r; j < 10; j++) {
                    if (j==9) {end = true; return;}
                    for (int k = 0; k < 9; k++) {
                        if (board[j][k]=='.') {
                            vector<bool> chre(10, true);
                            helper(board, j, k, chre, 9, end);
                            if (end) { return; }
                            board[r][c] = '.';
                            npos = true;
                            break;
                        }
                    }
                    if(npos) break;
                }
            }
        }
    }
    
    void solveSudoku(vector<vector<char>>& board) {
        vector<bool> ch(10, true);
        bool end = false;
        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') {
                    helper(board, r, c, ch, 9, end);
                    return;
                }
            }
        }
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