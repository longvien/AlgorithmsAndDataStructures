#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5+7;
const int inf = INT_MAX;

int st[4*MAXN];

void build(int l, int r, int id, vector<int>& arr) {
    if (l==r) { 
        st[id] = arr[l-1]; 
        return;
    }
    int mid = l+r >> 1;
    build(l, mid, 2*id, arr);
    build(mid+1, r, 2*id+1, arr);
    st[id] = min(st[2*id], st[2*id+1]);
}

void update(int l, int r, int upID, int id, int val) {
    if (upID < l || upID > r) 
        return;
    if (l==r) {
        st[id] = val;    
        return;
    }
    int mid = l+r >> 1;
    
    update(l, mid, upID, 2*id, val);
    update(mid+1, r, upID, 2*id+1, val);
    st[id] = min(st[2*id], st[2*id+1]);
}

int query(int l, int r, int id, int s, int e) {
    if (e < l || r < s) 
        return inf;
    if (l >= s && r <= e) 
        return st[id];
    int mid = l+r >> 1;

    int ans1 = query(l, mid, 2*id, s, e);
    int ans2 = query(mid+1, r, 2*id+1, s, e);

    return min(ans1, ans2);
}

signed main() {
    vector<int> arr = {9, 2, 6, 3, 1, 5, 7};
    build(1, 7, 1, arr);
    update(1, 7, 1, 1, 0);
    cout << query(1, 7, 1, 1, 7) << endl;
    for (int i = 1; i < 15; i++) {
        cout << st[i] << " ";
    }
    return 0;
}

