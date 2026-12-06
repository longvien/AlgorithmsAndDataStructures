#include <bits/stdc++.h>
using namespace std;

int BinarySearch(int l, int r, int val, const vector<int>& n) {
    if (l==r) 
        return (n[l]==val)? l : -1;

    int mid = l+r >> 1;
    if (val == n[mid]) return mid;
    if (val < n[mid]) 
        return BinarySearch(l, mid, val, n);
    else 
        return BinarySearch(mid+1, r, val, n);
}   

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> n1 = {1,2,3,4,5,6};
    cout << BinarySearch(0,n1.size()-1, 5, n1) << endl;
    return 0; 
}