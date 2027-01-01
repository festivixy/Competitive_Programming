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

const int N=45;

vvi create_map(int n,int m,vi a,vi b){
    bool g[N][N]={};
    int dep[N]={};
    FOR(i,0,m) g[a[i]][b[i]] = g[b[i]][a[i]] = 1;

    vi o;
    vvi e(4*n), c(2*n, vi(2*n));
    auto dfs=[&](auto&&dfs,int v)->void{
        int d = sz(o)+1;
        o.insert(o.end(), 3, v);
        FOR(w,1,n+1) if(g[v][w]){
            if(!dep[w]){
                dep[w] = dep[v]+1;
                dfs(dfs, w);
                o.pb(v);
            }else if(dep[w] < dep[v]) e[d].pb(w);
        }
    };
    dep[1]=1;
    dfs(dfs, 1);

    FOR(i,0,2*n) FOR(j,0,2*n){
        int d = i+j;
        c[i][j] = o[d];
        if(sz(e[d])){
            c[i][j]=e[d].back(), e[d].pop_back();
        }
    }
    return c;
}

static void solve(){
    int n, m; cin >> n >> m;
    vi a(m), b(m);
    FOR(i,0,m) cin >> a[i] >> b[i];

    vvi c = create_map(n, m, a, b);
    cout << sz(c) << '\n';
    each(r,c) cout << sz(r)<<' ';
    cout << "\n\n";
    each(r,c){
        each(x,r) cout << x<<' ';
        cout << '\n';
    }
}

__attribute__((weak)) int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin >> t;
    while(t--) solve();
}