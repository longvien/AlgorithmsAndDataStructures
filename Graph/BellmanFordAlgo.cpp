#include <bits/stdc++.h>
using namespace std;

#define int long long

const int INF = numeric_limits<int>::max();

struct Edge {
    int c, nb, w;
};

struct ANS {
    int dis;
    vector<int> path;
};

vector<Edge> edges;
unordered_map<int, int> bellmanFord(int s, int v) {
    unordered_map<int, int> pr, dis;
    for (Edge e : edges) {
        pr[e.c] = -1;
        pr[e.nb] = -1;
        dis[e.c] = INF;
        dis[e.nb] = INF;
    }
    dis[s] = 0;
    for (int i = 0; i < v; i++) {
        bool relax = false;
        for (Edge e : edges) {
            if (dis[e.c] != INF && dis[e.nb] > dis[e.c] + e.w) {
                dis[e.nb] = dis[e.c] + e.w;
                relax = true;
                pr[e.nb] = e.c;
            }
        }
        if (!relax) return dis;
    }
    return {{-1, -1}};
}

signed main() {
    int q, src, v;
    cin >> q >> src >> v;
    while (q--) {
        int c, n, w;
        cin >> c >> n >> w;
        Edge nE;
        nE.c = c; nE.nb = n; nE.w = w;
        edges.push_back(nE);
    }
    cout << "---------------------------------------" << "\n";
    unordered_map<int, int> ans = bellmanFord(src, v);
    if (ans.count(-1)) {
        cout << "Negative Cycle Detected!" << "\n";
    } else {
        vector<int> dis(v+1,0);
        for (auto& [u, v] : ans)
            dis[u] = v;
        for (int i = 1; i <= v; i++)
            cout << "Distance to source node" << i << ": " << dis[i] << "\n";
    }
    return 0;
}

//Worst O(V*E)