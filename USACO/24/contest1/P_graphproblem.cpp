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

const int N=4e5+5,P=1e9+7;
int p[N],w[N];
ll m[N],c[N],t[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    t[0]=1;
    FOR(i,1,n+1) t[i]=t[i-1]*10%P;
    iota(p, p+2*n, 0);
    fill_n(w, 2*n, 1);
    fill_n(m, 2*n, 1);

    auto get=[&](int x){
        ll v=0;
        for(; p[x] != x; x = p[x]){
            int y=p[x];
            c[x]=(c[x]*m[y]+c[y])%P;
            m[x]=m[x]*m[y]%P;
            p[x]=p[y];
            v=(v*m[x]+c[x])%P;
        }
        return pll(x,v);
    };
    int k=n;
    FOR(e,1,q+1){
        int a, b; cin >> a >> b;
        auto [x, u]=get(a);
        auto [y, v]=get(b);
        if(x==y) continue;
        p[x]=p[y]=++k;
        w[k]=w[x]+w[y];
        m[x]=t[w[y]], c[x]=(e*t[w[y]-1]+v)%P;
        m[y]=t[w[x]], c[y]=(e*t[w[x]-1]+u)%P;
    }
    FOR(i,1,n+1) cout << get(i).s << '\n';
}
