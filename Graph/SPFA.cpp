#include <bits/stdc++.h>
using namespace std;

#define int long long
const int INF = LLONG_MAX;
const int NINF = LLONG_MIN;

void nonFinite(int src, unordered_map<int, vector<pair<int, int>>>& adj, unordered_map<int, int>& dis) {
    queue<int> q;
    unordered_map<int, int> inq;
    dis[src] = NINF;
    q.push(src);
    inq[src] = 1;
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        inq[curr] = 0;
        for (auto& [c, nb] : adj[curr]) {
            if (dis[nb] != NINF && inq[nb] == 0) {
                dis[nb] = NINF;
                q.push(nb);
            }
        }        
    }
}

unordered_map<int, int> spfa(int src, unordered_map<int, vector<pair<int, int>>> adj, unordered_set<int> nodes) {
    unordered_map<int, int> dis, inqueue;
    vector<int> countEdges((int)nodes.size());
    for (auto& i : nodes)
        dis[i] = INF;
    dis[src] = 0;
    queue<int> q;
    q.push(src);
    inqueue[src] = 1;
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        inqueue[curr] = 0;
        if (dis[curr] == NINF) continue;
        for (auto& [c, e] : adj[curr]) {            
            if (dis[e] > dis[curr] + c) {
                countEdges[e] = countEdges[curr]+1;
                if (countEdges[e] > (int)nodes.size()) {
                    nonFinite(e, adj, dis);
                    continue;
                }
                dis[e] = dis[curr] + c;
                if (!inqueue[e]) {
                    inqueue[e] = 1;
                    q.push(e);
                }
            }
        }
    }
    return dis;
}


signed main() {
    unordered_map<int, vector<pair<int, int>>> adj;
    unordered_set<int> nodes;
    int src, e;
    cin >> src >> e;
    for (int i = 0; i < e; i++) {
        int c, n, cost;
        cin >> c >> n >> cost;
        adj[c].emplace_back(cost, n);
        nodes.insert(c); nodes.insert(n);
    }
    unordered_map<int, int> dis = spfa(src, adj, nodes);
    for (auto& [curr, le] : dis) {
        cout << curr << " " << le << "\n";
    }
    return 0;
}