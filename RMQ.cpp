#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
#define ll long long
#define endl "\n"
#define __WaffledCookies__ signed main
using namespace std;

//PROBLEM: RMQSQ - SPOJ 
const int N = 1e5 + 5, mod = 1e9 + 7, base = 167;
int tc, n, q;
int a[N], t[N][21];
void solve()
{
    cin >> n;
    for(int i = 1; i <= n; ++i) {
        cin >> a[i];
        t[i][0] = a[i];
    }
    for(int i = 1; (1 << i) <= n; ++i)
        for(int j = 1; j + (1 << i) - 1 <= n; ++j)
            t[j][i] = min(t[j][i - 1], t[j + (1 << (i - 1))][i - 1]);
    cin >> q;
    while(q--) {
        int l, r;
        cin >> l >> r;
        l++, r++;
        int tp = 31 - __builtin_clz(r - l + 1);
        cout << min(t[l][tp], t[r - (1 << tp) + 1][tp]) << endl;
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
