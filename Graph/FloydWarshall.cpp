#include <bits/stdc++.h>
using namespace std;

#define int long long
const int INF = numeric_limits<int>::max();

vector<int> PathReconstructor(vector<vector<int>>& dis, vector<vector<int>>& nxt, int v, int s, int e) { 
    if (nxt[s][e] == -1) return {-1};
    for (int k = 0; k < v; k++) {
        if (dis[s][k] != INF && dis[k][e] != INF && dis[k][k] < 0) return {-2};
    }
    // Shorter Way to check if Negative Cyle exist. Invented my own. if (nxt[s][s] != s || nxt[e][e] != e) {return {-2};}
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
            for (int j = 0; j < v; j++) {
                if (dis[i][k] != INF && dis[k][j] != INF && dis[i][k] + dis[k][j] < dis[i][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                    nxt[i][j] = k;
                }
            }
        }
    }
}

signed main() {
    int v = 2, e = 2;
    // int v, e;
    // cin >> v >> e;
    // vector<vector<int>> dis = vector<vector<int>>(v, vector<int>(v, INF));
    // vector<vector<int>> nxt = vector<vector<int>>(v, vector<int>(v,-1));
    vector<vector<int>> dis = {{0, 6}, {-7, 0}}, nxt = {{0,0}, {1,1}};
    // for (; e > 0; e--) {
    //     int u, v, c;
    //     cin >> u >> v >> c;
    //     dis[u][v] = c;
    //     nxt[u][v] = u;
    // }
    // for (int i = 0; i < v; i++) {
    //     dis[i][i] = 0;
    //     nxt[i][i] = i;
    // }
    FloydWarshall(v, dis, nxt);
    vector<int> ans = PathReconstructor(dis, nxt, 2, 0, 1);
    if (ans[0] == -1) {cout << "No valid path exist \n"; return 0;}
    else if (ans[0] == -2) {cout << "Negative Cycle Detected, no finite solution exist! \n"; return 0;}
    cout << "Shortest Path from node 2->0\n";
    for (auto& i : ans) {
        cout << i << " ";
    }
    return 0;
}