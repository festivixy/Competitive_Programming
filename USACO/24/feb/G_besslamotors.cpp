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

const int N=5e4+5;
vii g[N];
vi c[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, b, r, k; cin >> n >> m >> b >> r >> k;
    while(m--){
        int u, v, w; cin >> u >> v >> w;
        g[u].pb({v,w}),g[v].pb({u,w});
    }

    using ar = array<int,3>;
    priority_queue<ar,vector<ar>,greater<ar>> q;
    FOR(i,1,b+1) q.push({0,i,i});
    while(!q.empty()){
        auto [d, u, x]=q.top();
        q.pop();
        if(sz(c[u])==k || find(all(c[u]),x) != c[u].end()) continue;
        c[u].pb(x);
        for(auto [v, w] : g[u]) if(w <= r-d && sz(c[v]) < k) q.push({d+w,v,x});
    }

    vi ans;
    FOR(i,b+1,n+1) if(sz(c[i])==k) ans.pb(i);
    cout << sz(ans) << '\n';
    each(x, ans) cout << x << '\n';
}
