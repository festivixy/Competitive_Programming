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

const int N=1e6+5;
unsigned char g[2][N];

void solve(){
    int n, m, k;cin >> n >> m >> k;
    int e=n+m, w=max(n,m)-1, neg=0;
    int lo[2][2]={{e+1,e+1},{e+1,e+1}}, hi[2][2]={};
    FOR(i,0,k){
        char v; int r, c; cin >> v >> r >> c;
        neg |= v=='-';
        FOR(o,0,2){
            int d = r+(o ? m+1-c : c), y = (v=='-')^(d&1);
            g[o][d] |= 1<<y;
            lo[o][y]=min(lo[o][y],d),hi[o][y]=max(hi[o][y],d);
        }
    }

    ll ans = !hi[0][0] + !hi[0][1];
    if(n==2 && m==2 && !neg) ans--;
    FOR(o, 0, min({n,m,2})){
        int nx[2]={e,e};
        FORR(d,2,e){
            FOR(y,0,2) if(g[o][d+1]>>y&1) nx[y] = d+1;
            int x = d&1;
            if(lo[o][!x] <= d) continue;
            ans += hi[o][x] <= d;
            int l = max(d+w,hi[o][!x]), r = nx[x]-1;
            l += !((l-d)&1);
            if(l <= r) ans += (r-l)/2+1;
        }
    }
    FOR(o,0,2) fill(g[o], g[o]+e+1, 0);

    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}