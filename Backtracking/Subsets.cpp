#include <bits/stdc++.h>
using namespace std;


void genSubsets(vector<vector<int>>& ss, vector<int>& currArr, const vector<int>& arr, int idx) {
    if (idx == arr.size()) {
        ss.push_back(currArr);
        return;
    }

    genSubsets(ss, currArr, arr, idx+1);
    currArr.push_back(arr[idx]);
    genSubsets(ss, currArr, arr, idx+1);
    currArr.pop_back();
}


signed main() {
    vector<int> arr = {1,2,3}, currArr;
    int round = 0;
    vector<vector<int>> ss;
    genSubsets(ss, currArr, arr, round);
    for (auto& i : ss) {
        for (auto& a : i) {
            cout << a << " ";
        }
        cout << "\n";
    }
    return 0;
}