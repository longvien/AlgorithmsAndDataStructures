/**
 *    author:  l513n
 *    created: 03.12.2026 23:36:53
**/
#pragma GCC optimize("O3")
#include <bits/stdc++.h>

using namespace std;

#define int long long
#define elif else if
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

struct SegmentT {
    vector<int> st;
    SegmentT(int n) {
        st = vector<int>(4*n);
    }
    void update(int l, int r, int x, int y, int id) {
        if (x < l || x > r) return;
        if (l == r) {
            st[id] = y; 
            return;
        }

        int mid = l+r >> 1;
        update(l, mid, x, y, 2*id);
        update(mid+1, r, x, y, 2*id+1);

        st[id] = st[2*id] + st[2*id+1];
    }
    
    int getSum(int l, int r, int s, int e, int id) {
        if (s <= l && r <= e) return st[id];
        if (r < s || l > e) return 0;
        
        int mid = l+r >> 1;
        int g1 = getSum(l, mid, s, e, 2*id);
        int g2 = getSum(mid+1, r, s, e, 2*id+1);

        return g1+g2;
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    SegmentT s(n);
    while(q--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t==1) {
            s.update(1, n, l, r, 1);
        } else {
            cout << s.getSum(1, n, l, r, 1) << endl;
        }
    }

    return 0;
}