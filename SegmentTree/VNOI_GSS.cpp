/**
 *    author:  l513n
 *    created: 04.12.2026 17:16:49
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

const int maxN = 1e5+7;
const int infNe = numeric_limits<int>::min();
int st[4*maxN];

vector<int> nr;

void build(int l, int r, int id) {
    if (l==r) { 
        st[id] = nr[l-1];
        return;
    }
    int mid = l+r >> 1;
    build(l, mid, 2*id);
    build(mid+1, r, 2*id+1);
    st[id] = max({st[2*id], st[2*id+1]});
}

int getM(int l, int r, int s, int e, int id) {
    if (r < s || e < l) return infNe;
    if (s <= l && r <= e) return st[id];
    int mid = l+r >> 1;

    int g1 = getM(l, mid, s, e, 2*id);
    int g2 = getM(mid+1, r, s, e, 2*id+1);

    return max({g1, g2, g1 + g2});
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    f(i,0,n) {
        int curr;
        cin >> curr;
        nr.push_back(curr);
    }
    build(1,n,1);
    cin >> q;
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << getM(1,n,l,r,1) << endl;
    }
    return 0;
}