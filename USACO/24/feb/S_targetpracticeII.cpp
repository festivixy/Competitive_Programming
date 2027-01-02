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

const int N=4e4+5;
ll c[2][N],x[N],t[3*N];

void solve(){
    int n; ll X; cin >> n >> X;
    vll y, a[2], b[2];
    FOR(i,0,n){
        cin >> c[0][i] >> c[1][i] >> x[i];
        y.pb(c[0][i]),y.pb(c[1][i]);
        c[0][i]*=-1;
    }
    FOR(i,0,4*n){
        int z; cin >> z;
        a[z < 0].pb(abs(z));
    }
    int k=sz(a[1])-n;
    if(k < 0 || k > 2*n){cout << "-1\n"; return;}

    sort(all(y));
    FORR(i,0,k) b[1].pb(y[i]);
    FOR(i,k,2*n) b[0].pb(-y[i]);
    ll ans=0;
    FOR(z,0,2){
        sort(all(a[z]));
        int e=sz(a[z]);
        ll l=-1e9, r=2e18;
        while(l < r){
            ll m=l+(r-l)/2;
            FOR(i,0,n) t[i]=(m-c[z][i])/x[i];
            FOR(i,n,e) t[i]=(m-b[z][i-n])/X;
            sort(t, t+n);
            inplace_merge(t, t+n, t+e);
            bool ok=true;
            FOR(i,0,e) ok &= t[i] >= a[z][i];
            if(ok) r=m;
            else l=m+1;
        }
        ans+=r;
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
