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

const int N=5e5+5,S=100,L=S*S+S;
const ll inf=2e18;
ll k[L+S],a[S],t[S],q[N],ans[N];
array<int,3> w[2505];

void solve(){
    int n, m; cin >> n;
    FOR(i,0,n){
        cin >> q[i];
        q[i] = q[i]<<19|i;
    }
    sort(q, q+n);
    cin >> m;
    FOR(i,0,m) cin >> w[i][0] >> w[i][1] >> w[i][2];
    sort(w, w+m);
    w[m] = {1000000001,1,1};

    fill(k, k+L+S, inf);
    fill(a, a+S, inf);
    k[S] = a[0] = 0;
    ll b = 1, g = 2e9;
    int o = 0, j=0;
    auto get=[&](int x){
        x -= o;
        ll r = 2*inf, y = 0;
        if(x >= L) y = (x-L)/b+1, x -= y*b;
        FOR(u,0,S) r = min(r, a[u]+k[S+x-u]);
        return r+y*g;
    };
    FOR(i,0,m+1){
        auto [p,d,c] = w[i];
        for(; j < n && (q[j]>>19) < p; j++) ans[q[j]&((1<<19)-1)] = get(q[j]>>19);
        FOR(u,0,S){
            t[u] = get(p-1+u);
            if(u) t[u] = min(t[u], t[max(u-d,0)]+c);
        }
        o = p-1;
        copy(t, t+S, a);
        FOR(u,1,L) k[S+u] = min(k[S+u], k[S+max(u-d,0)]+c);
        if(c*b < g*d) b=d,g=c;
    }

    FOR(i,0,n) cout << ans[i] << " \n"[i==n-1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}