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

const int N=1e4+5,P=1e9+7;
ll inv[N],p[N],h[N],w[N],ans[N];
int o[N],id[N],pr[N];
bool in[N];

void solve(){
    int n, m; cin >> n >> m;
    FOR(i,1,n+1){
        cin >> p[i];
        h[i]=id[i]=in[i]=0;
    }
    vvi g(n+1);
    vii e(m);
    for(auto &[u, v] : e){
        cin >> u >> v;
        g[u].pb(v),g[v].pb(u);
    }

    int k=1;
    o[1]=id[1]=1, pr[1]=0;
    FOR(i,1,n+1) each(v, g[o[i]]) if(!id[v]) o[id[v]=++k]=v, pr[v]=o[i];
    vector<vvi> c(n+1);
    for(auto [u, v] : e) if(pr[u] != v && pr[v] != u){
        vi x, y;
        while(u != v){
            if(id[u] > id[v]) x.pb(u), in[u]=1, u=pr[u];
            else y.pb(v), in[v]=1, v=pr[v];
        }
        reverse(all(x));
        x.insert(x.end(),all(y));
        c[u].pb(x);
    }

    auto ev=[&](const vll &a,int v){
        ll q=1, x=0, y=0;
        FOR(i,0,sz(a)){
            int d=sz(g[v])-(v > 1)-2*i;
            ll z=a[i]*q%P;
            if(!d){
                x=(x+z)%P;
                break;
            }
            ll b=(1-p[v]+P)*inv[d]%P;
            x=(x+z*p[v])%P, y=(y+z*b)%P;
            q=q*b%P*2*(i+1)%P;
        }
        return pll(x,y);
    };
    auto mul=[&](const vi &x){
        ll z=1;
        each(u, x) z=z*w[u]%P;
        return z;
    };
    vvll a(n+1);
    FORR(i,1,n+1){
        int v=o[i];
        a[v]={1};
        each(x, c[v]){
            ll z=mul(x);
            a[v].pb(0);
            FORR(j,1,sz(a[v])) a[v][j]=(a[v][j]+a[v][j-1]*z)%P;
        }
        w[v]=ev(a[v],v).s;
    }

    h[1]=1;
    FOR(i,1,n+1){
        int v=o[i];
        ans[v]=h[v]*ev(a[v],v).f%P;
        each(u, g[v]) if(pr[u]==v && !in[u]) h[u]=h[v]*w[v]%P;
        each(x, c[v]){
            ll z=mul(x);
            vll b=a[v];
            FOR(j,1,sz(b)) b[j]=(b[j]+(P-z)*b[j-1])%P;
            b.pop_back();
            z=h[v]*ev(b,v).s%P;
            FOR(t,0,2){
                ll y=z;
                each(u, x) h[u]=(h[u]+y)%P, y=y*w[u]%P;
                reverse(all(x));
            }
        }
    }
    FOR(i,1,n+1) cout << ans[i] << " \n"[i==n];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    inv[1]=1;
    FOR(i,2,N) inv[i]=(P-P/i)*inv[P%i]%P;
    int t; cin >> t;
    while(t--) solve();
}
