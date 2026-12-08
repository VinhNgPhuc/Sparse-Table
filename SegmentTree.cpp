#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define ll long long
#define endl "\n"
#define __WaffledCookies__ signed main
using namespace std;

// PROBLEM: RANGE UPDATE QUERIES - CSES
const int N = 2e5 + 5, mod = 1e9 + 7, base = 167;
int tc, n, q;
ll a[N], t[4*N], lazy[4*N];
void build(int id, int l, int r)
{
    if(l == r) {
        t[id] = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(2 * id, l, mid);
    build(2 * id + 1, mid + 1, r);
    t[id] = t[2 * id] + t[2 * id + 1];
    return;
}
void push(int id, int l, int r, ll val)
{
    t[id] += val * (r - l + 1);
    lazy[id] += val;
    return;
}
void down(int id, int l, int r)
{
    if(!lazy[id]) return;
    int mid = (l + r) / 2;
    push(2 * id, l, mid, lazy[id]);
    push(2 * id + 1, mid + 1, r, lazy[id]);
    lazy[id] = 0;
    return;
}
void update(int u, int v, ll val, int id, int l, int r)
{
    if(u > r || l > v) return;
    if(u <= l && r <= v) {
        push(id, l, r, val);
        return;
    }
    down(id, l, r);
    int mid = (l + r) / 2;
    update(u, v, val, 2 * id, l, mid);
    update(u, v, val, 2 * id + 1, mid + 1, r);
    t[id] = t[2 * id] + t[2 * id + 1];
    return;
}
ll get(int pos, int id, int l, int r)
{
    if(pos > r || l > pos) return 0;
    if(l == r) return t[id];
    down(id, l, r);
    int mid = (l + r) / 2;
    ll t1 = get(pos, 2 * id, l, mid), t2 = get(pos, 2 * id + 1, mid + 1, r);
    return t1 + t2;
}
void solve()
{
    cin >> n >> q;
    for(int i = 1; i <= n; ++i) cin >> a[i];
    build(1, 1, n);
    while(q--) {
        int tp, l, r, u;
        cin >> tp >> l;
        if(tp < 2) {
            cin >> r >> u;
            update(l, r, u, 1, 1, n);
        }
        else cout << get(l, 1, 1, n) << endl;
    }
    return;
}
__WaffledCookies__()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    tc = 1;
    //cin >> tc;
    while(tc--) solve();
    return 0;
}
