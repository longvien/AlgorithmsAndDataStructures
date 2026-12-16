#include <bits/stdc++.h>
using namespace std;


void topoSortI(int curr, unordered_set<int>& v, unordered_map<int, int>& inRStack, vector<int>& ans, unordered_map<int, vector<int>>& adj) {
    for (int& i : adj[curr]) {
        if (inRStack[i]) {
            ans = {-1};
            return;
        }
        if (!v.count(i)) {
            inRStack[i] = 1;
            topoSortI(i, v, inRStack, ans, adj);
            if (ans[0] == -1) return;
        }
    }
    inRStack[curr] = 0;
    v.insert(curr);
    ans.push_back(curr);
}

vector<int> topoSort(unordered_map<int, vector<int>> adj) {
    unordered_set<int> v;
    unordered_map<int, int> inRStack;
    vector<int> ans = {};
    for (auto& [i, neib] : adj) {
        if (!v.count(i)) {
            inRStack[i] = 1;
            topoSortI(i, v, inRStack, ans, adj);
        }
    }
    reverse(ans.begin(), ans.end());
    return ans;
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
    return !v.empty()? v : vector<int>{-1};

}

signed main() {
    unordered_map<int, vector<int>> adj = {{3,{}},{4,{5}},{5,{6, 7}},{6,{7}},{7,{}}, {0,{1}},{1,{4, 2, 3}},{2,{3}}};
    unordered_map<int, vector<int>> cycleTest = {{0, {1}}, {1, {2}},{2, {0}}};
    vector<int> bfsTopo = kahnAlgo(adj);
    for (int& i : bfsTopo) {
        cout << i << " ";
    }
    cout << "\n";
    vector<int> topoNormal = topoSort(adj);
    for (int& i : topoNormal) {
        cout << i << " ";
    }
    cout << "\n";
    return 0;
}