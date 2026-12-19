#include <bits/stdc++.h>
using namespace std;

#define udmI unordered_map<int,int>
#define vi vector<int>

void dfs(unordered_set<int>& v, vector<vector<int>>& ans, vi& inStack, stack<int>& s, unordered_map<int, vector<int>>& adj, udmI& disc, udmI& low, int curr, int& timer) {
    disc[curr] = timer; low[curr] = timer;
    timer++;
    for (auto& i : adj[curr]) {
        if (!v.count(i)) {
            v.insert(i);
            inStack[i] = 1;
            s.push(i);
            dfs(v, ans, inStack, s, adj, disc, low, i, timer);
            low[curr] = min(low[curr], low[i]);
        } else if (inStack[i]) {
            low[curr] = min(low[curr], disc[i]);
        }
    }
    if (low[curr]==disc[curr]) {
        vector<int> scc;
        int c;
        do {
            c = s.top();
            s.pop();
            inStack[c] = 0;
            scc.push_back(c);
        } while (c!=curr);
        ans.push_back(scc);
    }
}

vector<vector<int>> tarjan(unordered_map<int, vector<int>> adj, int num) {
    vector<vector<int>> ans;
    unordered_set<int> v;
    udmI disc, low;
    vi inStack(num, 0);
    stack<int> s;
    int timer = 0;

    for (auto& [n, nei] : adj) {
        if (!v.count(n)) {
            v.insert(n);
            inStack[n] = 1;
            s.push(n);
            dfs(v, ans, inStack, s, adj, disc, low, n, timer);
        }
    }
    return ans;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 5;
    unordered_map<int, vector<int>> adj = {{0,{1}}, {1,{2,3}}, {2,{0}}, {3,{2,4}}, {4,{}}};
    vector<vector<int>> SCCs = tarjan(adj, n);
    for (auto& i : SCCs) {
        for (auto& j : i) {
            cout << j << " ";
        }
        cout << "\n";
    }
    return 0;
}