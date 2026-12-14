#include <bits/stdc++.h>
using namespace std;

#define int long long

const int INF = numeric_limits<int>::max();
const int NINF = numeric_limits<int>::min();

struct Edge {
    int c, nb, w;
};

struct ANS {
    int dis;
    vector<int> path;
};

vector<Edge> edges;

// Note that pr is for path reconstruction back to parent. Not needed for now.
unordered_map<int, int> bellmanFord(int s, int v) {
    unordered_map<int, int> pr, dis;
    for (Edge e : edges) {
        pr[e.c] = -1;
        pr[e.nb] = -1;
        dis[e.c] = INF;
        dis[e.nb] = INF;
    }
    dis[s] = 0;
    for (int i = 0; i <= v; i++) {
        bool relax = false;
        for (Edge e : edges) {
            if (dis[e.c] != INF && (dis[e.c] == NINF || dis[e.nb] > dis[e.c] + e.w)) {
                if (i == v) {
                    dis[e.nb] = NINF;
                    pr[e.nb] = -1;
                    continue;
                }
                dis[e.nb] = dis[e.c] + e.w;
                relax = true;
                pr[e.nb] = e.c;
            }
        }
        if (!relax) return dis;
    }
    return dis;
}

signed main() {
    int e, src, v;
    cin >> e >> src >> v;
    while (e--) {
        int c, n, w;
        cin >> c >> n >> w;
        Edge nE;
        nE.c = c; nE.nb = n; nE.w = w;
        edges.push_back(nE);
    }
    cout << "---------------------------------------" << "\n";
    unordered_map<int, int> ans = bellmanFord(src, v);
    vector<int> dis(v+1,0);
    for (auto& [node, cost] : ans)
        dis[node] = cost;
    for (int i = 0; i < v; i++)
        cout << "Distance to node " << i << ": " << dis[i] << "\n";
    return 0;
}

//Worst O(V*E)


