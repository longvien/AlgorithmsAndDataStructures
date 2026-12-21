#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(vector<vector<int>>& ans, vector<int>& curr, const int& k, const int& n, int& idx) {
        if (curr.size() == k) {
            ans.push_back(curr);
            return;
        }

        for (int i = idx; i <= n; i++) {
            if (curr.size() + (n-idx+1) < k) continue; // if nrCurrEle + allOtherEle left < k => Not valid => Prune
            int org = idx;
            idx = i+1;
            curr.push_back(i);
            solve(ans, curr, k, n, idx);
            curr.pop_back();
            idx = org;
        }
    }
    
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans;
        vector<int> curr;
        int idx = 1;
        solve(ans, curr, k, n, idx);
        return ans;
    }
};

signed main() {
    Solution n;
    vector<vector<int>> ans = n.combine(4, 2);
    for (auto& i : ans) {
        for (auto& j : i) {
            cout << j << " ";
        }
        cout << "\n";
    }    
    return 0;
}