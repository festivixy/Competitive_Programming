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

const int N=2e5+5;
int a[N],c[N],o[N],t[N];
ll d[N][3],ans[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n;
    FOR(i,1,n+1) cin >> a[i] >> c[i];

    auto pull=[&](int v){
        if(2*v > n){
            FOR(x,0,3) d[v][x] = x==t[v] ? 0 : c[v];
            return;
        }
        fill_n(d[v], 3, 1e18);
        FOR(x,0,3) FOR(y,0,3){
            int l=min(x,y), r=max(x,y), m=clamp(t[v],l,r);
            ll w=d[2*v][x]+d[2*v+1][y];
            FOR(z,l,r+1) d[v][z] = min(d[v][z],w+(z==m ? 0 : c[v]));
        }
    };
    auto upd=[&](int v,int x){
        t[v]=x;
        for(; v; v >>= 1) pull(v);
    };
    FORR(v,1,n+1) t[v]=2, pull(v);

    iota(o, o+n, 1);
    sort(o, o+n, [&](int x,int y){
        return a[x] < a[y];
    });
    cin >> q;
    vii b(q);
    FOR(i,0,q) cin >> b[i].f, b[i].s=i;
    sort(all(b));

    int i=0, j=0;
    for(auto [m, k] : b){
        for(; i < n && a[o[i]] < m; i++) upd(o[i],0);
        for(j = max(i,j); j < n && a[o[j]]==m; j++) upd(o[j],1);
        ans[k] = d[1][1];
    }
    FOR(k,0,q) cout << ans[k] << '\n';
}
