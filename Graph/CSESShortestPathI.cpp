/**
 *    author:  l513n
 *    created: 07.12.2026 21:25:38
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
#define f(i, a, n) for (int i = a; i < n; i++)

template <typename T>
using matrix = vector<vector<T>>;
template <typename T>
using max_heap = priority_queue<T, vector<T>, less<T>>;
template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;

unordered_map<int, vector<pair<int, int>>> adj;
unordered_map<int, int> dis;
vector<int> ans;
void solve(int& n) {   
    min_heap<pair<int, int>> pq;
    dis[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [cost, curr] = pq.top();
        pq.pop();
        if (dis[curr] < cost) continue;
        for (auto& [node, d] : adj[curr]) {
            if (dis[node] > dis[curr] + d) {
                dis[node] = dis[curr] + d;
                pq.push({dis[node], node});
            }
        }
    }
    for (auto& [curr, d] : dis) {
        ans[curr] = d;
    }
    f(i,1,n+1) {
        cout << ans[i] << " ";
    }
}


signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    f(i,0,m) {
        int a,b,c;
        cin >> a >> b >> c;
        adj[a].pb({b, c});
        dis[a] = numeric_limits<int>::max();
        dis[b] = numeric_limits<int>::max(); 
    }
    ans = vector<int>(n+1);
    solve(n);
    return 0;
}
