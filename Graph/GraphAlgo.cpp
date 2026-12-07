#include<bits/stdc++.h>
using namespace std;


unordered_map<int, vector<pair<int, int>>> adj = {
    {1, {{2, 1}, {5, 2}}},
    {2, {{1, 1}, {3, 0}, {5, 3}}},
    {3, {{2, 0}, {4, 1}}},
    {4, {{3, 1}, {5, 1}}}, 
    {5, {{1,2}, {2, 3}, {4, 1}}}
};


vector<int> dijkstra(int s, int e) {
    unordered_map<int, int> dis, pr;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> path;
    for (auto& [node, nei] : adj) {
        dis[node] = numeric_limits<int>::max();
        pr[node] = -1;
    }
    dis[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [cost, curr] = pq.top();
        pq.pop();
        if (dis[curr] < cost) continue;
        if (curr == e) {
            int c = curr;
            while (c != -1) {
                path.push_back(c);
                c = pr[c];
            }
            reverse(path.begin(), path.end());
            return path;
        }
        for (auto& [node, d] : adj[curr]) {
            if (dis[node] > dis[curr] + d) {
                dis[node] = dis[curr] + d;
                pr[node] = curr;
                pq.push({dis[node], node});
            }
        }
    }
    return {-1};
}
















signed main() {
    vector<int> ans = dijkstra(1,4);
    for (int i : ans) cout << i << " ";
    return 0;
}