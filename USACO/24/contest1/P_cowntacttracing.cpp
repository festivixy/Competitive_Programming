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

const int N=1e5+5,INF=1e9;
vi g[N];
int p[N],o[N],z[N],a[N],u[N],r[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, m=1; string t; cin >> n >> t;
    FOR(i,1,n){
        int x, y; cin >> x >> y;
        x--,y--;
        g[x].pb(y),g[y].pb(x);
    }
    FOR(i,0,n) each(v, g[o[i]]) if(!i || v != o[p[i]]) p[m]=i, o[m++]=v;

    auto go=[&](int *d){
        FORR(i,1,n) d[p[i]] = min(d[p[i]],d[i]+1);
        FOR(i,1,n) d[i] = min(d[i],d[p[i]]+1);
    };
    FOR(i,0,n) z[i] = t[o[i]]=='1' ? INF : 0;
    go(z);

    cin >> q;
    while(q--){
        int d, ans=0; cin >> d;
        FOR(i,0,n) a[i] = z[i] > d ? 0 : INF, u[i] = z[i] ? 0 : -INF, r[i]=-1;
        go(a);
        bool bad=false;
        FORR(i,0,n){
            bad |= z[i] && a[i] > d;
            if(r[i] >= u[i]) u[i]=-INF;
            if(u[i] >= 0 && (!i || u[i]+1+a[p[i]] > d)){
                ans++;
                u[i]=-INF, r[i]=max(r[i],d-a[i]);
            }
            if(!i) break;
            u[p[i]] = max(u[p[i]],u[i]+1);
            r[p[i]] = max(r[p[i]],r[i]-1);
        }
        cout << (bad ? -1 : ans) << '\n';
    }
}
