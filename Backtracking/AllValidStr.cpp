#include <bits/stdc++.h>
using namespace std;

void solve(vector<string>& ans, string& currP) {
    if (currP.size()==2) { // An valid answer complete
        ans.push_back(currP);
        return;
    }
    for (char i : {'A', 'B'}) {
        currP+=i; // Apply
        solve(ans, currP); // Explore
        currP.pop_back(); // Undo
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> ans;
    string currP = "";
    solve(ans, currP);
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << "\n";
    }
    return 0;
}