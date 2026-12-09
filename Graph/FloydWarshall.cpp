#include <bits/stdc++.h>
using namespace std;

#define int long long
const int INF = numeric_limits<int>::max();

vector<int> PathReconstructor(vector<vector<int>>& nxt, int s, int e) { 
    if (nxt[s][e] == -1) return {-1};
    vector<int> path;
    while (s != e) {
        path.push_back(e);
        e = nxt[s][e];
    }
    path.push_back(s);
    reverse(path.begin(), path.end());
    return path;
}
void FloydWarshall(int v, vector<vector<int>>& dis, vector<vector<int>>& nxt) {
    for (int k = 0; k < v; k++) {
        for (int i = 0; i < v; i++) {
            if (i==k) continue;
            for (int j = 0; j < v; j++) {
                if (dis[i][k] != INF && dis[k][j] != INF && dis[i][k] + dis[k][j] < dis[i][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                    nxt[i][j] = k;
                }
            }
        }
    }
    for (int i = 0; i < v; i++) {
        if (dis[i][i] < 0) {
            cout << "Negative Cycle Detected \n";
        }
    }
}

signed main() {
    int v, e;
    cin >> v >> e;
    vector<vector<int>> dis = vector<vector<int>>(v, vector<int>(v, INF));
    vector<vector<int>> nxt = vector<vector<int>>(v, vector<int>(v,-1));
    for (; e > 0; e--) {
        int u, v, c;
        cin >> u >> v >> c;
        dis[u][v] = c;
        nxt[u][v] = u;
    }
    for (int i = 0; i < v; i++) {
        dis[i][i] = 0;
        nxt[i][i] = i;
    }
    FloydWarshall(v, dis, nxt);
    vector<int> ans = PathReconstructor(nxt, 2, 0);
    if (ans[0] == -1) {cout << "Negative Cycle Detected, no finite answer exist! \n"; return 0;}
    cout << "Shortest Path from node 2->0\n";
    for (auto& i : ans) {
        cout << i << " ";
    }
    cout << "\n";
    cout << dis[2][0] << "\n";
    return 0;
}