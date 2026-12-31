#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vii = vector<pii>;
using vvi = vector<vi>;
using vvll = vector<vll>;
using vb = vector<bool>;
using vs = vector<string>;

#define f first
#define s second
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define each(x, v) for (auto& x : v)

void solve(){
    ll n, m, k, r, c; cin >> n >> m >> k >> r >> c;
    if(min(n, m) < 3){cout << "0\n"; return;}
    if(k == n*m){cout << (n-2)*(m-2)-min({r-1, n-r, c-1, m-c}) << '\n'; return;}

    ll ans = 0;
    FOR(o,0,2){
        ll a=max(r, n-r+1), b = max(c, m-c+1);
        // FOR(h, 3, n+1){// FOR(w, 3, m+1){
        for(ll v : {a, n, k/4+1, k/2+2-m, (k+a+4)/6, (k+a+4-2*m)/3}) FOR(d,-2,3){
            ll h = min(max(v+d, 3LL), n);
            ll u = min(m, k/2+2-h), x=h-a, e = k+4-2*h-2*b;
            for(ll w : {u, b, b+x, b+e/3, b+e/3+1, b+(e-x)/2, b+(e-x)/2+1, b+(a+e)/4, b+(a+e)/4+1}){
                w = min(w, u);
                ll l = k+4-2*h-2*w, y = w-b;
                // if(l < 0) break;
                ll cur = 1LL*(h-2)*(w-2);
                if(x > 0 && y > 0) cur-=x*y-min({l, x, y})*(max(x, y)-1);
                ans = max(ans, cur);
            }
        }
        swap(n, m), swap(r, c);
    }

    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}