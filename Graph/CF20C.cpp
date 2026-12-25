/**
 *    author:  l513n
 *    created: 24.12.2026 23:23:45
**/
#pragma GCC optimize("O3")
#include <bits/stdc++.h>

using namespace std;

#define int long long
#define elif else if
#define cot continue
#define endl "\n"
#define MOD 1000000007
#define EPS 0.000000001
#define all(x) x.begin(), x.end()
#define len(x) (int)x.size()
#define sqr(x) ((x) * (x))
#define cube(x) ((x) * (x) * (x))
#define low_bit(x) ((x) & (-(x)))
#define srt(x) sort(all(x))
#define maxel(x) *max_element(all(x))
#define minel(x) *min_element(all(x))
#define sum(x) accumulate(all(x), 0LL)
#define pb push_back
#define mp make_pair
#define is_even(x) ((x & 1) == 0)
#define is_odd(x)  ((x & 1) == 1)
#define ff(i, a, n) for (int i = a; i < n; i++)
#define fb(i, a, n) for(int i = a; i >= n; i--)
template <typename T>
using matrix = vector<vector<T>>;
template <typename T>
using max_heap = priority_queue<T, vector<T>, less<T>>;
template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;

void solve() {
    int n, m;
    cin >> n >> m;
    unordered_map<int, vector<pair<int, int>>> adj;
    vector<int> pr(n+1, -1), dis(n+1, LLONG_MAX);
    ff(i,0,m) {
        int a, b, w;
        cin >> a >> b >> w;
        adj[a].push_back({b,w});
        adj[b].push_back({a,w});
    }
    dis[1] = 0;
    min_heap<pair<int, int>> pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [cost, node] = pq.top();
        pq.pop();
        if (cost > dis[node]) continue;
        if (node==n) break;
        for (auto& [ne, nc] : adj[node]) {
            if (dis[ne] > cost+nc) {
                dis[ne] = cost+nc;
                pr[ne] = node;
                pq.push({dis[ne], ne});
            }
        }
    }
    if (pr[n]==-1) {
        cout << -1 << "\n";
    } else {
        int curr = n;
        vector<int> path;
        while (curr!=-1) {
            path.pb(curr);
            curr = pr[curr];
        }
        fb(i,path.size()-1, 0) {
            cout << path[i] << " ";
        }
        cout << "\n";
    }
    return;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
