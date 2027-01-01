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

const int N=805,P=1e9+7,inf=1e6;
int g[N],d[N][N];
ll w[N][N],inv[N],fac[N];

void solve(){
    int n, h; cin >> n >> h;
    FOR(i,1,n+1){
        cin >> g[i];
        if(i > 2) g[i] += g[i-2];
    }

    int m = n-1, z = g[n]-g[m];
    int k[2];
    ll v[2];
    auto add=[&](int t,int c,ll x){
        if(c > k[t]) return;
        if(c < k[t]) k[t]=c,v[t]=0;
        v[t] = (v[t]+x)%P;
    };
    FORR(l,1,m+1) FOR(r,l,m+1){
        k[0] = k[1] = inf;
        v[0] = v[1] = 0;
        if(l == r) k[l&1]=0,v[l&1]=1;
        FOR(t,0,2){
            if((l > 1 && (l^t)&1) || (r < m && (r^t)&1)) continue;
            int q = r+((r^t)&1);
            for(int a = l+((l^t)&1), c = r-((r^t)&1); a < c;){
                int x = g[a]-g[l-1]-g[q]+g[c-1];
                if(!x) add(t, d[l][a]+d[a+1][c-1]+d[c][r]+1, w[l][a]*w[c][r]%P*w[a+1][c-1]%P);
                if(x <= 0) a+=2;
                if(x >= 0) c-=2;
            }
        }
        if(l == 1) FOR(b,1,r) if(g[r+((r^b^1)&1)] == g[b]){
            add(~b&1, d[1][b]+d[b+1][r]+1, w[1][b]*w[b+1][r]%P);
        }
        if(r == m) FOR(b,l,m) if(g[b]-g[l-1] == ((n^b)&1 ? -z : z)){
            add(b&1, d[l][b]+d[b+1][m]+1, w[l][b]*w[b+1][m]%P);
        }
        int t = k[1] < k[0];
        d[l][r]=k[t];
        w[l][r] = k[t] < inf ? v[t]*inv[k[t]]%P : 0;
    }

    int x = k[h], y = z ? inf : k[!h]+1;
    if(min(x,y) >= inf){cout << "-1 0\n"; return;}
    ll ans=0;
    if(x <= y) ans += v[h]*fac[x]%P;
    if(y <= x) ans += v[!h]*fac[y-1]%P;
    cout << min(x,y)<<' ' << ans%P << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    inv[0] = inv[1] = fac[0] = fac[1] = 1;
    FOR(i,2,N) inv[i] = (P-P/i)*inv[P%i]%P, fac[i] = fac[i-1]*(i-1)%P;

    int t; cin >> t;
    while(t--) solve();
}