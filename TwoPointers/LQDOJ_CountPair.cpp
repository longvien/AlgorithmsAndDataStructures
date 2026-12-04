/**
 *    author:  l513n
 *    created: 04.12.2026 22:43:18
**/
// #pragma GCC optimize("O3")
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

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a;
    f(i,0,n) {
        int curr;
        cin >> curr;
        a.pb(curr);
    }
    int l = 0, r = n-1, total = 0;
    vector<int> c(n);
    while (l!=r) {
        if (a[l] + a[r] < k) {
            l++;
            continue;
        } elif (a[l] + a[r] > k) {
            r--;
            continue;
        }
        if (a[l] == a[r]) {
            int nr = r-l+1;
            total += nr*(nr-1)/2;
            cout << total << endl;
            return;
        }
        c[l]++;
        r--;
        while (l!=r && a[r] == a[r+1]) {
            c[l]++;
            r--;
        }
        total += c[l];
        r++;
        l++;
        while (l!=r && a[l-1] == a[l]) {
            c[l] = c[l-1];
            total += c[l];
            l++;
        }
    }
    cout << total << endl;
    return;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
