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
vii g[N];
int d[N],len[N],q[N],rk[N];
pii b[N];
ll w[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, t=0; cin >> n >> m;
    while(m--){
        int x, y, z; cin >> x >> y >> z;
        g[y].pb({z,x});
        d[x]++;
    }
    FOR(i,1,n+1) if(!d[i]) q[t++]=i;

    for(int l = 0, r; l < n; l = r){
        r=t;
        sort(q+l, q+r, [&](int x,int y){
            return b[x] < b[y];
        });
        FOR(i,l,r){
            int u=q[i];
            rk[u] = i > l && b[u]==b[q[i-1]] ? rk[q[i-1]] : i;
            for(auto [z, v] : g[u]){
                pii k={z,rk[u]};
                if(len[v] <= len[u] || k < b[v]) b[v]=k, len[v]=len[u]+1, w[v]=w[u]+z;
                if(!--d[v]) q[t++]=v;
            }
        }
    }
    FOR(i,1,n+1) cout << len[i] << ' ' << w[i] << '\n';
}
