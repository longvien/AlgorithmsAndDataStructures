#include <bits/stdc++.h>

using namespace std;

#define int long long
#define elif else if
#define cot continue
#define endl "\n"
#define fi first
#define se second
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
#define fi first
#define se second

class Solution {
public:
    vector<pair<int, int>> dir = {{-1, 0}, {1,0}, {0, 1}, {0, -1}};
    int shortestPath(vector<vector<int>>& grid, int k) {
        vector<vector<pair<int, int>>> cb(grid.size(), vector<pair<int, int>>(grid[0].size(), {INT_MAX, INT_MIN}));
        vector<vector<vector<int>>> vis(grid.size(), vector<vector<int>>(grid[0].size(), vector<int>(k+1)));
        cb[0][0] = {0,k};
        queue<tuple<int, int, int, int>> q;
        int best = INT_MAX;
        vis[0][0][k] = 1;
        q.push({0, k, 0, 0});
        while (!q.empty()) {
            auto [cost, ck, cr, cc] = q.front();
            q.pop();
            if (cr == grid.size()-1 && cc == grid[0].size()-1) {best = min(best, cost);}
            for (auto& [dr, dc] : dir) {
                int nr = cr + dr, nc = cc + dc;
                if (0 > nr || nr >= grid.size() || 0 > nc || nc >= grid[0].size()) continue;
                int nk;
                if (grid[nr][nc]==1) {
                    nk = ck-1;
                } else {nk = ck;}
                if (nk < 0 || vis[nr][nc][nk] || cb[nr][nc].fi < cost+1 && cb[nr][nc].se > nk) {continue;}
                else if (cb[nr][nc].fi >= cost+1 && cb[nr][nc].se <= nk) {
                    cb[nr][nc].fi = cost+1;
                    cb[nr][nc].se = nk;
                }
                vis[nr][nc][nk] = 1;
                q.push({cost+1, nk, nr, nc});
            }
        }
        if (best==INT_MAX) return -1;
        return best;
    }
};