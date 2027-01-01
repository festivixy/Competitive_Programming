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

const int N=1e5+5,K=15,P=1e9+7;
int d[N][K+1][5],deg[N],xr[N];
ll w[N],z[N];

void solve(){
    int n; cin >> n;
    FOR(i,1,n+1) w[i] = 1, z[i] = deg[i] = xr[i] = 0;
    memset(d[1], 0, n*sizeof d[0]);
    FOR(i,1,n){
        int u, v; cin >> u >> v;
        deg[u]++,deg[v]++;
        xr[u]^=v,xr[v]^=u;
    }
    deg[1]=0;

    auto tot=[&](int v){
        ll r = w[v]+z[v];
        FOR(j,0,K) r += d[v][j][1]+(ll)d[v][j][4];
        return r%P;
    };
    FOR(i,2,n+1) for(int v = i; deg[v] == 1;){
        int p = xr[v];
        ll t = tot(v), q = w[p];
        FOR(j,0,K){
            auto&[x,y,a,b,c] = d[p][j];
            ll u = j ? d[v][j-1][1] : w[v], g = d[v][j+1][0]+(ll)d[v][j+1][3];
            c = (c*t+b*u+y*g)%P;
            b = (b*t+a*u+x*g)%P;
            a = (a*t+q*g)%P;
            y = (y*t+x*u)%P;
            x = (x*t+q*u)%P;
        }
        z[p] = (z[p]*t+q*(d[v][0][0]+(ll)d[v][0][3]))%P;
        w[p] = q*t%P;

        deg[v]=0;
        xr[p] ^= v;
        deg[p]--;
        v = p;
    }
    cout << tot(1) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}