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

const int N=305,INF=1e9;
int a[N],b[N],c[N],lo[7],hi[7],w[128];
int t[N][128],d[N][N][128];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, g=0, m=0, ans=-2e6; cin >> n >> k;
    FOR(i,1,n+1) cin >> a[i];
    a[0]=a[n+1]=1e6;
    for(int i = 0, p = 0, x; i <= k; i++, p = x){
        x=n+1;
        if(i < k) cin >> x;
        FOR(j,p+1,x) ans+=b[m++]=a[j];
        ans+=max(a[p],a[x]);
        if(x-p < 2) continue;
        lo[g]=min(a[p],a[x]), hi[g]=max(a[p],a[x]);
        w[1<<g++]=x-p-1;
    }
    sort(b, b+m);

    FOR(x,1,1<<g) w[x]=w[x&(x-1)]+w[x&-x];
    FORR(l,0,m+1){
        FOR(x,1,1<<g){
            int r=l+w[x];
            t[l][x]=INF;
            if(r > m) continue;
            FOR(j,0,g) if(x>>j&1 && (w[1<<j] > 1 || x==1<<j)){
                int v=max(0,lo[j]-b[l])+max(0,b[r-1]-hi[j]);
                if(r-l > 1) v+=d[l+1][r-1][x^(1<<j)];
                t[l][x]=min(t[l][x],v);
            }
        }
        FOR(r,l,m+1) FOR(x,1,1<<g){
            int &v = d[l][r][x] = INF;
            if(w[x] > r-l) continue;
            if(w[x] < r-l) v=d[l+1][r][x];
            for(int y = x; y; y = (y-1)&x) v=min(v,t[l][y]+d[l+w[y]][r][x^y]);
        }
    }
    cout << ans+d[0][m][(1<<g)-1] << '\n';
}
