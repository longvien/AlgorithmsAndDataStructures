#include <bits/stdc++.h>
using namespace std;
#define elif else if

#define fi first
#define se second
template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        int mCost = INT_MAX;
        unordered_map<int, vector<pair<int, int>>> adj;
        unordered_map<int, pair<int, int>> inpq; // cost k 
        for (int i = 0; i < n; i++) inpq[i] = {INT_MAX, INT_MAX};
        for (auto& i : flights) {
            adj[i[0]].push_back({i[1], i[2]});
        }
        min_heap<tuple<int, int, int>> pq;
        pq.push({0, src, -1});
        inpq[src] = {0, -1};
        while (!pq.empty()) {
            auto [dist, curr, stop] = pq.top();
            pq.pop();
            if (curr==dst&&stop<=k) {
                mCost=min(mCost,dist);
                return mCost;
            }
            if (stop+1>k) continue;
            for (auto& neigh:adj[curr]) {
                int nDis=dist+neigh.se;
                if (nDis==inpq[neigh.fi].fi&&stop+1==inpq[neigh.fi].se) continue;
                else if (nDis<=inpq[neigh.fi].fi||stop+1<=inpq[neigh.fi].se) {
                    inpq[neigh.fi].fi=nDis;
                    inpq[neigh.fi].se=stop+1;
                    pq.push({dist+neigh.se, neigh.fi, stop+1});
                }   
            }
        }
        return -1;
    }
};

signed main() {
    Solution n;
    int num = 3;
    vector<vector<int>> flights = {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}};
    int src = 0;
    int dst = 2;
    int k = 1;
    int ans = n.findCheapestPrice(num, flights, src, dst, k);
    cout << ans << "\n";
    return 0;
}