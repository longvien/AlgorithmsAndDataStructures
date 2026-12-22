class Solution {
public:
    vector<pair<int, int>> dir = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    void solve(int cr, int cc, int cIdx, bool& flag, const string& word, const vector<vector<char>>& board, vector<vector<int>>& vis) {
        if (cIdx == word.size()) {
            flag = true;
            return;
        }
        for (auto& [dr, dc] : dir) {
            int nr = cr + dr; int nc = cc + dc;
            if (0 > nr || nr >= board.size() || 0 > nc || nc >= board[0].size() || vis[nr][nc]) continue;
            if (board[nr][nc] == word[cIdx]) {
                vis[nr][nc] = 1;
                solve(nr, nc, cIdx+1, flag, word, board, vis);
                if (flag) return;
                vis[nr][nc] = 0;
            } 
        }
    }
    bool exist(vector<vector<char>>& board, string word) {
        int idx = 0, n = board.size(), m = board[0].size();
        bool flag = false;
        vector<vector<int>> vis(n, vector<int>(m));
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < m; c++) {
                if (board[r][c] == word[idx]) {
                    vis[r][c] = 1;
                    solve(r, c, idx+1, flag, word, board, vis);
                    if (flag) return flag;
                    vis[r][c] = 0;
                }
            }
        }
        return flag;
    }
};