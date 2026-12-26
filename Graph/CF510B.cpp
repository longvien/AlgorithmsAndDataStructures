    /**
     *    author:  l513n
     *    created: 25.12.2026 21:43:15
    **/
    // #pragma GCC optimize("O3")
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
    #define vvtiii vector<vector<tuple<int, int, int>>>
    #define vtiii vector<tuple<int, int, int>>
    
    vector<pair<int, int>> dir = {{1,0},{-1,0},{0,1},{0,-1}};

    bool cD(int cr, int cc, vector<string>& grid, vvtiii& visPr, const int& n, const int& m, bool& fl) {
        for (auto& [dr, dc] : dir) {
            int nr = cr + dr; int nc = cc + dc;
            if (0 > nr || nr >= n || 0 > nc || nc >= m || get<1>(visPr[cr][cc]) == nr && get<2>(visPr[cr][cc]) == nc) continue;
            if (grid[nr][nc] == grid[cr][cc]) {
                if (get<0>(visPr[nr][nc])) {
                    fl = true;
                    return true;
                } else {
                    visPr[nr][nc] = {1, cr, cc};
                    cD(nr, nc, grid, visPr, n ,m, fl);
                }
            }
        }
        if (fl) return true;
        return false;
    }
    void solve() {
        int n, m;
        cin >> n >> m;
        vvtiii visPr(n, vtiii(m, {0, -1, -1}));
        vector<string> grid;
        string curr;
        f(i,0,n) {
            cin >> curr;
            grid.pb(curr);
        }
        f(i,0,n) {
            f(j,0,m) {
                if (!get<0>(visPr[i][j])) {
                    bool fl = false;
                    visPr[i][j] = {1, -1, -1};
                    bool ans = cD(i, j, grid, visPr, n, m, fl);
                    if (ans) {
                        cout << "Yes" << endl;
                        return;
                    }
                }
            }
        }
        cout << "No" << endl; 
        return;
    }

    signed main() {
        ios_base::sync_with_stdio(false);
        cin.tie(nullptr);
        solve();
        return 0;
    }
