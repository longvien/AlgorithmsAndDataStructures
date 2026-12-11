#include<bits/stdc++.h>
using namespace std;

template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;
#define endl '\n'

vector<tuple<int, int, int>> Prim(unordered_map<int, vector<pair<int, int>>> adj, int src) {
    vector<tuple<int, int, int>> ans;
    min_heap<tuple<int, int, int>> pq;
    unordered_set<int> s;
    int total = 0;
    pq.push({0, src, src});
    while(!pq.empty()) {
        auto [c, curr, nxt] = pq.top();
        pq.pop();
        if (s.count(nxt)) continue;
        for (auto& [cost, nb] : adj[nxt])
            pq.push({cost, curr, nb});
        total += c;
        s.insert(nxt); 
        ans.emplace_back(c, curr, nxt);
    }
    for (auto& [u, v] : adj) {
        if (s.count(u)) continue;
        ans.emplace_back(0, u, u);
    }
    cout << total << endl;
    return ans;
}

signed main() {
    unordered_map<int, vector<pair<int, int>>> adj = {{0, {{-3, 2}, {4, 1}}}, {1, {{4, 0}, {10, 2}}}, {2, {{-3, 0}, {16, 1}}}, {3, {{}}}};
    vector<tuple<int, int, int>> ans = Prim(adj, 0);
    for (auto& [c, u, v] : ans) {
        cout << u  << " - " << v << " with cost of  " << c << endl;
    }
    return 0;

}