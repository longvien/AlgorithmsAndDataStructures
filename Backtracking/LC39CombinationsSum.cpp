#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(int& sIdx, int& cS, const int& t, vector<vector<int>>& ans, vector<int>& curr, const vector<int>& arr) {
        if (cS == t) {
            ans.push_back(curr);
            return;
        }

        if (cS > t || sIdx == arr.size()) return;
        sIdx++;
        solve(sIdx, cS, t, ans, curr, arr);
        sIdx--;
        curr.push_back(arr[sIdx]);
        int org = cS;
        cS += arr[sIdx];
        solve(sIdx, cS, t, ans, curr, arr);
        cS = org;
        curr.pop_back();
    }

    vector<vector<int>> combinationSum(vector<int>& c, int t) {
        vector<vector<int>> ans;
        vector<int> curr;
        int cS = 0, idX = -1;
        solve(idX, cS, t, ans, curr, c);
        return ans;
    }
};

signed main() {
    vector<int> p = {2,3,6,7}; int t = 2;
    Solution n;
    vector<vector<int>> ans = n.combinationSum(p, t);
    for (auto& i : ans) {
        for (auto& j : i) {
            cout << j << " ";
        }
        cout << "\n";
    }    
    return 0;
}