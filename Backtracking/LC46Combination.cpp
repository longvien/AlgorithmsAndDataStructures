#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solve(unordered_map<int, int>& used, vector<vector<int>>& ans, vector<int>& curr, const vector<int>& arr) {
        if (curr.size()==arr.size()) {
            ans.push_back(curr);
            return;
        }

        for (int i = 0; i < arr.size(); i++) {
            if (used[arr[i]]) continue; // Pruning
            used[arr[i]] = 1; // Apply
            curr.push_back(arr[i]); // Apply
            solve(used, ans, curr, arr); // Explore
            used[arr[i]] = 0; // Undo
            curr.pop_back(); // Undo
        }
    }
    vector<vector<int>> permute(vector<int>& nums) {
        unordered_map<int, int> used;
        vector<vector<int>> ans;
        vector<int> curr;
        for (int i = 0; i < nums.size(); i++) used[nums[i]] = 0;
        solve(used, ans, curr, nums);
        return ans;
    }
};