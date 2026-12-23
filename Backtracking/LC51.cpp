//N-Queens
#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    void solve(vector<vector<string>>& ans, vector<string>& curr, int cr, vector<pair<int, int>>& queens, const int& n) {
        if (cr == n) {
            ans.push_back(curr);
            return;
        }
        for (int cc = 0; cc < n; cc++) {
            bool valid = true;
            for (auto [qr, qc] : queens) {
                if (cr == qr || cc == qc || abs(abs(cc-qc) - abs(cr - qr)) == 0) {
                    valid = false;
                    break;
                }
            }
            if (!valid) continue;
            curr[cr][cc] = 'Q';
            queens.emplace_back(cr, cc);
            solve(ans, curr, cr+1, queens, n);
            queens.pop_back();
            curr[cr][cc] = '.';
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<pair<int, int>> vis;
        vector<vector<string>> ans;
        vector<string> curr(n, string(n, '.'));
        vector<pair<int, int>> q;
        int cr = 0;
        for (int cc = 0; cc < n; cc++) {
            curr[cr][cc] = 'Q';
            q.emplace_back(cr, cc);
            solve(ans, curr, cr+1, q, n);
            curr[cr][cc] = '.';
            q.pop_back();
        }
        return ans;
    }
};

signed main() {
    Solution p;
    int n = 4;
    vector<vector<string>> ans = p.solveNQueens(n);
    for (auto& i : ans) 
    {
        for (auto& k : i) {
            cout << k << "\n";
        }
        cout << "\n";
    }
    return 0;
}