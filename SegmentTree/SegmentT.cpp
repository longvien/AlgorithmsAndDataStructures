#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5+7;
const int inf = INFINITY;

int st[4*MAXN];

void build(int l, int r, int id, int arr) {
    if (l==r) { 
        st[id] = arr[l]; 
        return;
    }
    int mid = l+r >> 1;
    build(l, mid, 2*id, arr);
    build(mid+1, r, 2*id+1, arr);
    
    st[i] = min(st[2*id], st[2*id+1]);
}

void update(int l, int r, int id, int val) {
    if (id < l || id > r) 
        return;
    if (l==r) 
        st[id] = val;    
    int mid = l+r >> 1;
    
    update(l, mid, 2*id, val);
    update(mid+1, r, 2*id+1, val);

    st[i] = min(st[2*id], st[2*id+1]);
}

int query(int l, int r, int id, int u, int v) {
    if (v < l || r < u) 
        return inf;
    if (l >= u && r <= v) 
        return st[id];
    int mid = l+r >> 1;

    int ans1 = query(l, mid, 2*id, u, v);
    int ans2 = query(mid+1, r, 2*id+1, u, v);

    return return min(ans1, ans2);
}

signed main() {
    vector<int> arr = {9, 2, 6, 3, 1, 5, 7};
    build(0, 6, 0);

    return 0;
}