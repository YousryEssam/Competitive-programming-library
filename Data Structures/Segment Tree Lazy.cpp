#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define mem(arr, value) memset(arr, value, sizeof(arr))
#define lOO 0x3f3f3f3f3f3f3f3f
///////////////////////////////////////////////////////////

// Lazy segment tree: range add, range sum.
//
//   LazySegTree seg(a);   // build from a 0-indexed array
//   seg.add(l, r, val);   // add val to every element of a[l..r]
//   seg.query(l, r);      // sum of a[l..r]
//
// lazy[idx] is an addition that is already inside seg[idx] but not yet inside
// its children, so push() has to carry it down before a partial visit.
struct LazySegTree {
    int n;
    vector<ll> seg, lazy;

    LazySegTree(const vector<ll>& a) : n(sz(a)), seg(4 * max(1, sz(a))), lazy(4 * max(1, sz(a)), 0) {
        if (n) build(1, 0, n - 1, a);
    }
    void build(int idx, int s, int e, const vector<ll>& a) {
        lazy[idx] = 0;
        if (s == e) { seg[idx] = a[s]; return; }
        int md = (s + e) >> 1;
        build(2 * idx, s, md, a);
        build(2 * idx + 1, md + 1, e, a);
        seg[idx] = seg[2 * idx] + seg[2 * idx + 1];
    }
    // add val to the whole range [s, e] of node idx
    void apply(int idx, int s, int e, ll val) {
        seg[idx] += val * (e - s + 1);
        lazy[idx] += val;
    }
    void push(int idx, int s, int e) {
        if (lazy[idx] == 0 || s == e) return;
        int md = (s + e) >> 1;
        apply(2 * idx, s, md, lazy[idx]);
        apply(2 * idx + 1, md + 1, e, lazy[idx]);
        lazy[idx] = 0;
    }
    void add(int idx, int s, int e, int l, int r, ll val) {
        if (l > e || r < s) return;
        if (s >= l && e <= r) { apply(idx, s, e, val); return; }
        push(idx, s, e);
        int md = (s + e) >> 1;
        add(2 * idx, s, md, l, r, val);
        add(2 * idx + 1, md + 1, e, l, r, val);
        seg[idx] = seg[2 * idx] + seg[2 * idx + 1];
    }
    ll query(int idx, int s, int e, int l, int r) {
        if (l > e || r < s) return 0;
        if (s >= l && e <= r) return seg[idx];
        push(idx, s, e);
        int md = (s + e) >> 1;
        return query(2 * idx, s, md, l, r) + query(2 * idx + 1, md + 1, e, l, r);
    }
    void add(int l, int r, ll val) { if (n) add(1, 0, n - 1, l, r, val); }
    ll query(int l, int r) { return n ? query(1, 0, n - 1, l, r) : 0; }
};
