#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(int idx, vector<int>& curr, const vector<int>& arr, vector<vector<int>>& ans, int& cS, const int& t, bool first) {
        if (cS == t) {
            ans.push_back(curr);
            return;
        }

        if (idx == arr.size() || cS > t) return;
        curr.push_back(arr[idx]);
        cS += arr[idx];
        solve(idx+1, curr, arr, ans, cS, t, false);
        cS -= arr[idx];
        curr.pop_back();
        solve(idx+1, curr, arr, ans, cS , t, false);
    }
    void helper(vector<int>& curr, const vector<int>& arr, vector<vector<int>>& ans, const int& t) {
        int cS = 0;
        for (int i = 0; i < arr.size(); i++) {
            if (i > 0 && (arr[i] == arr[i-1])) continue;
            curr.push_back(arr[i]);
            cS = arr[i];
            solve(i+1, curr, arr, ans, cS, t, true);
            curr.pop_back();
        }
    }
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> ans;
        vector<int> curr;
        int cS = 0, idx = 0;
        set<vector<int>> v;
        helper(curr, candidates, ans, target);
        return ans;
    }
};

signed main() {
    vector<int> can = {2,5,2,1,2};
    int t = 5;
    Solution n;
    vector<vector<int>> ans = n.combinationSum2(can, t);
    for (auto& i : ans) {
        for (auto& j : i) {
            cout << j << " ";
        }
        cout << "\n";
    }    
    return 0;
}