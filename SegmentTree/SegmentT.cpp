#include<bits/stdc++.h>
using namespace std;

// Ex : Solve RMQ
struct SegmentTree {
    vector<int> st, arr;
    SegmentTree(int n, vector<int> inArr) {
        this->st = vector<int>(4*n);
        this->arr = inArr;
    }
    void build(int l, int r, int i) {
        if (l==r) st[i] = arr[l]; return; // Leaf node hold interval [x,x] => min available is arr[x] 
        int mid = l+r >> 1; // (l+r)/2
        build(l, mid , 2*i);
        build(mid+1, r, 2*i+1);
        st[i] = min(st[2*i], st[2*i+1]);
    }
    void update(int l, int r, int i, int n) {
        if (l > i || r < i) return; // if lies out of range => PRUNE
        if (l==r) st[i] = n; return; // Found need update node.
        int mid = l+r >> 1; // (l+r)/2
        update(l, mid, i, n);
        update(mid+1, r, i, n);
        st[i] = min(st[2*i], st[2*i+1]);
    }
    int query(int l, int r, int i , int cl, int cr, int ans = numeric_limits<long long>::max()) {
        if (cl > r || cr < l) return;
        if (l <= cl && cr <= r) return ans = min(ans, st[i]);
        int mid = cl+cr >> 1;
        int rA = min(query(l, r, 2*i, cl, mid, ans), query(l, r, 2*i+1, mid+1, cr, ans));
        return ans = min(ans, rA);
    }
};

signed main() {
    
    return 0;
}