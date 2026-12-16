#include <bits/stdc++.h>
using namespcace std;

bool cyclDetection() {

}

vector<int> topoSort() {

}

vector<int> kahnAlgo(unordered_map<int, vector<int>> adj) {
    unordered_map<int, int> inDeg;
    queue<int> q;
    vector<int> v;
    for (auto& [n, neib] : adj) {
        for (int& i : adj[neigb]) {
            inDeg[i]++;
        }
    }
    for (auto& [n, d] : inDeg) {
        if (d==0) {
            q.push(n);
        }
    } 
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        v.push_back(curr);
        for (auto& i : adj[curr]) {
            inDeg[i]--;
            if (!inDeg[i]) {
                q.push(i);
            }
        }
    }
    return v;

}

signed main() {
    
    return 0;
}