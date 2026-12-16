#include <bits/stdc++.h>
using namespace std;

// bool cyclDetection() {
//     return false;
// }

vector<int> topoSort() {
    return {};
}

vector<int> kahnAlgo(unordered_map<int, vector<int>> adj) {
    unordered_map<int, int> inDeg;
    queue<int> q;
    vector<int> v;
    for (auto& [n, neib] : adj) {
        if (!inDeg.count(n)) {
            inDeg[n] = 0;
        }
        for (int& i : neib) {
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
    unordered_map<int, vector<int>> adj = {{0,{1}},{1,{2, 4, 3}},{2,{3}},{3,{}},{4,{5}},{5,{6, 7}},{6,{7}},{7,{}}};
    vector<int> bfsTopo = kahnAlgo(adj);
    for (int& i : bfsTopo) {
        cout << i << " ";
    }
    return 0;
}