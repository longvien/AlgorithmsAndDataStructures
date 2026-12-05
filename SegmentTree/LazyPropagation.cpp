#include <bits/stdc++.h>
using namespace std;

const int maxN = 1e5+7;
const int inf = numeric_limits<int>::max();

long long st[4*maxN], lz[4*maxN]; 
// st[id] : min of Segment including all updates apply to that nodes
// lz[id] : update that was applied to itself already but not yet to it children.
vector<int> arr;

void build(int l, int r, int id) {
    if (l==r) { st[id] = arr[l-1]; return; }
    int mid = l+r >> 1;
    build(l, mid, 2*id);
    build(mid+1, r, 2*id+1);
    st[id] = min(st[2*id], st[2*id+1]);
} // O(n)

void payChild(int l, int r, int id) {
    if (!lz[id]) return;
    if(l!=r) {
        for (int child : {2*id, 2*id+1}) {
            st[child] += lz[id];
            lz[child] += lz[id];
        }
    }
    lz[id] = 0;
}

void update(int l, int r, int i, int id, int val) {
    if (i < l || i > r) return;    
    payChild(l, r, id); // Update subtree first incase of lazy range query has executed(RangeUpdate with LazyPropagation). 
    if (l==r) { 
        st[id] = val; 
        return; 
    }
    int mid = l+r >> 1;
    update(l, mid, i, 2*id, val);
    update(mid+1, r, i, 2*id+1, val);
    st[id] = min(st[2*id], st[2*id+1]);
}

void lazyUpdate(int l, int r, int s, int e, int id, int val) { // Add val to all element in range [s,e]
    if (r < s || e < l) return;
    if (s <= l && r <= e) {    
        st[id] += val;
        lz[id] += val;
        return;
    }
    payChild(l, r, id);
    int mid = l+r >> 1;
    lazyUpdate(l, mid, s, e, 2*id, val);
    lazyUpdate(mid+1, r, s, e, 2*id+1, val);
    st[id] = min(st[2*id], st[2*id+1]);
} // Reduce from O(n) to O(log n)

int getMin(int l, int r, int s, int e, int id) {
    if (r < s || e < l) return inf;
    payChild(l,r,id);
    if (s <= l && r <= e) return st[id];
    int mid = l+r >> 1;
    int g1 = getMin(l, mid, s, e, 2*id);
    int g2 = getMin(mid+1, r, s, e, 2*id+1);

    return min(g1, g2);
} // O(logn)

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    arr = {9, 2, 6, 3, 1, 5, 7};
    build(1,7,1);
    cout << getMin(1,7,1,7,1) << endl;
    lazyUpdate(1,7,3,5,1,10);
    cout << getMin(1,7,1,7,1) << endl;
    update(1,7,5,1,0);
    cout << getMin(1,7,1,7,1) << endl;
    return 0;
}
// Range Add + RMQ Segment T with Lazy Propagation