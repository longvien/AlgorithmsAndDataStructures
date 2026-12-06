/**
 *    author:  l513n
 *    created: 06.12.2026 23:05:23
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

void solve(int nr, const vector<int>& n, const int& sz) {
    int l = 0, r = sz-1, lid = -1;
    while (l!=r) {
        int mid = l+r >> 1;
        if (n[mid] > nr) {
            lid = mid+1;
            r = mid;
            continue;
        } else if (n[mid] < nr){
            l = mid + 1;
            continue;
        } else {
            cout << mid+1 << endl;
            return;
        }
    }
    if (n[l]>=nr) lid = l+1;
    cout << lid << endl;
}       

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, last = 0;
    vector<int> arr;
    cin >> n;
    f(i,0,n) {
        int curr;
        cin >> curr;
        curr += last;
        last = curr;
        arr.pb(curr);
    }
    cin >> q;
    while (q--) {
        int curr;
        cin >> curr;
        solve(curr, arr, n);
    }
    return 0;
}
