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


int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q; cin >> q;
    while(q--){
        ll a, b, l, r, t;cin >> a >> b >> l >> r >> t;
        ll h = t/2;
        auto g=[&](ll c){
            ll res = 0;
            while(c){
                ll k = c/3;
                res += !a + max(0LL, min(b,k)-max(a,1LL)+1);
                c -= k+1;
            }
            return res;
        };

        ll ans = max(0LL, min(b,r)-max({a,l,h+1})+1);
        if(l <= h) ans += g(t+min(r,h)+1)-g(t+l);
        cout << ans << '\n';
    }
}