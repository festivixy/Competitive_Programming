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

const int N=3e5+5;
const ll INF=1e18;
int c[N];
ll w[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, n; string a; cin >> k >> n >> a;
    FOR(i,0,n) cin >> c[i];
    FOR(i, 0, n-k+1) FOR(j,0,k) w[i] += (a[i+j]=='M') == !!j ? c[i+j] : 0;

    if(k==1){
        sort(w, w+n);
        FOR(i,0,n) cout << (w[i+1]+=w[i],w[i]) << '\n';
        return 0;
    }

    auto dfs=[&](auto&&dfs,int l,int r)->vvll{
        vvll d(9);
        int m=(l+r)/2;
        bool lf = r-l < 4*k-4;
        vvll p,q;
        if(!lf) p=dfs(dfs,l,m), q=dfs(dfs,m,r);
        FOR(x,0,k) FOR(y,0,k){
            vll &v=d[3*x+y];
            v.assign((r-l-x-y)/k+1, INF);
            if(lf){
                v[0]=0;
                FOR(i, l+x, r-y-k+1){
                    v[1] = min(v[1],w[i]);
                    FOR(j, i+k, r-y-k+1) v[2] = min(v[2],w[i]+w[j]);
                }
                continue;
            }
            FOR(t,0,k){
                vll &b=p[3*x+t], &g=q[3*(t ? k-t : 0)+y];
                ll z = t ? w[m-t] : 0;
                int i=0, j=0;
                while(1){
                    ll &u=v[i+j+!!t];
                    u = min(u,b[i]+g[j]+z);
                    if(i+1==sz(b) && j+1==sz(g)) break;
                    if(j+1==sz(g) || (i+1 < sz(b) && b[i+1]-b[i] < g[j+1]-g[j])) i++;
                    else j++;
                }
            }
        }
        return d;
    };
    vll ans=dfs(dfs,0,n)[0];
    FOR(i,1,sz(ans)) cout << ans[i] << '\n';
}
