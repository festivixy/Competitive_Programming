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

const int N=2e5+5,P=1e9+7;
int p[N],k[N],dep[N],up[N];
ll inv[N],a[N],c[N],g[N],h[N],w[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    dep[1]=up[1]=inv[1]=1;
    FOR(i,2,n+1){
        cin >> p[i];
        int u = p[i], v = up[u];
        k[u]++;
        dep[i] = dep[u]+1;
        up[i] = dep[u]-dep[v] == dep[v]-dep[up[v]] ? up[v] : u;
        inv[i] = (P-P/i)*inv[P%i]%P;
    }

    FORR(i,2,n+1){
        a[i]=1;
        if(k[i]) a[i] = (1+c[i]*inv[k[i]])%P*dep[i]%P*inv[dep[i]-1]%P;
        c[p[i]] = (c[p[i]]+a[i])%P;
    }
    FOR(i,2,n+1){
        int u = p[i];
        g[i] = (k[u]*(g[u]-1)-c[u]+a[i]-(k[u]-1)*(h[u]*inv[dep[u]]%P))%P;
        h[i] = (h[u]+g[i])%P;
        w[i] = (w[u]+a[i]*inv[dep[i]])%P;
        a[i]+=w[u];
    }

    while(q--){
        int x, y; cin >> x >> y;
        int u=x, v=y;
        if(dep[u] < dep[v]) swap(u,v);
        while(dep[u] > dep[v]) u = dep[up[u]]>=dep[v] ? up[u] : p[u];
        while(u != v){
            if(up[u] != up[v]) u=up[u],v=up[v];
            else u=p[u],v=p[v];
        }

        ll ans = u==x ? g[x]-g[y] : a[x]-w[u]+h[u]*inv[dep[u]]%P-g[y];
        cout << (ans%P+P)%P << '\n';
    }
}