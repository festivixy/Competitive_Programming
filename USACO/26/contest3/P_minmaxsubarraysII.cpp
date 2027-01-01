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
array<int,4> c[N];
int e[2][N],p[N],a[N],deg[N],xr[N],vis[N];

void solve(){
    int n, q;cin >> n >> q;
    FOR(i,1,q+1) cin >> c[i][1] >> c[i][2] >> c[i][3] >> c[i][0];
    sort(c+1, c+q+1);
    FOR(i,0,q+2) deg[i] = xr[i] = vis[i] = 0;
    vis[0] = vis[q+1] = 1;

    auto fnd=[&](int x){
        while(p[x] != x) x = p[x] = p[p[x]];
        return x;
    };
    bool bad=false;
    FOR(z,0,2){
        FOR(i, 1, n+2) p[i] = i, e[z][i] = z*(q+1), a[i]=0;
        FOR(i,1,q+1){
            int x = z ? i : q+1-i;
            if(c[x][1] != z+1) continue;
            for(int j = fnd(c[x][2]); j <= c[x][3]; j = fnd(j)){
                e[z][j]=x,p[j]=j+1;
                deg[x]++;
                xr[x] ^= j;
                bad |= e[0][j] > x;
            }
        }
    }

    int cnt = 0;
    auto go=[&](int v,int i){
        while(1){
            vis[v]=1,a[i]=v;
            cnt++;
            v ^= e[0][i]^e[1][i];
            if(vis[v]) return;
            xr[v] ^= i;
            if(--deg[v] != 1) return;
            i = xr[v];
        }
    };
    FOR(v,1,q+1) if(!vis[v] && deg[v] == 1) go(v, xr[v]);
    FOR(i,1,n+1) FOR(z,0,2) if(!a[i] && !vis[e[z][i]]){
        go(e[z][i], i);
    }

    if(bad || cnt < q){cout << "-1\n"; return;}
    FOR(i,1,n+1) cout << c[a[i] ? a[i] : e[0][i]][0] << " \n"[i==n];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}