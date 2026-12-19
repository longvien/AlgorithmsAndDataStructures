#include <bits/stdc++.h>
using namespace std;

// Construct finishing order
void f1Order(unordered_map<int, vector<int>>& adj, stack<int>& ans, unordered_set<int>& vis, int curr) {
    for (int& n : adj[curr]) {
        if (!vis.count(n)) {
            vis.insert(n);
            f1Order(adj, ans, vis, n);
        }
    }
    ans.push(curr);
    vis.insert(curr);
}
// Call traverse func(construct finishing order)
stack<int> fOrder(unordered_map<int, vector<int>> adj) {
    stack<int> ans;
    unordered_set<int> vis;
    for (auto& [n, neib] : adj) {
        if (!vis.count(n)) {
            vis.insert(n);
            f1Order(adj, ans, vis, n);
        }
    }
    return ans;
}

// Core Kosaraju's Algorithn
vector<vector<int>> kosaraju (unordered_map<int, vector<int>>& adj) {
    unordered_map<int, vector<int>> revAdj;
    vector<vector<int>> ans;
    for (auto& [n, neib] : adj) {
        for (auto& i : neib) {
            revAdj[i].push_back(n);
        }
    } // Build transpose
    
    stack<int> finishOrder = fOrder(adj);
    vector<int> currSCC;
    stack<int> s;
    unordered_set<int> vis;

    while (!finishOrder.empty()) { // Process src node first (longest finish time)
        int curr = finishOrder.top();
        finishOrder.pop();
        if (vis.count(curr)) continue;
        s.push(curr);
        vis.insert(curr);
        while (!s.empty()) {
            int c = s.top();
            s.pop();
            currSCC.push_back(c);
            for (int& ne : revAdj[c]) {
                if (!vis.count(ne)) {
                    s.push(ne);
                    vis.insert(ne);
                }
            }       
        }
        ans.push_back(currSCC);
        currSCC.clear();
    }

    return ans;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unordered_map<int, vector<int>> adj = {{0,{1}}, {1,{2,3}}, {2,{0}}, {3,{4}}, {4,{}}}; // Example
    vector<vector<int>> SCCs = kosaraju(adj);
    for (auto& i : SCCs) {
        for (auto& j : i) {
            cout << j << " ";
        }
        cout << "\n";
    }
    return 0;
}