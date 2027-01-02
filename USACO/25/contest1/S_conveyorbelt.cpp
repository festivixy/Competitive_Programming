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

const int N=1005,Q=2e5+5;
const int D[]={-1,1,-N,N};
int g[N*N],st[N*N],p[Q],ans[Q];
bool bad[N*N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    FOR(i,0,q){
        int x, y; char c; cin >> x >> y >> c;
        p[i] = x*N+y;
        g[p[i]] = D[string("LRUD").find(c)];
    }
    FOR(i,1,n+1) fill_n(bad+i*N+1, n, 1);

    int cur = n*n;
    auto go=[&](int v){
        bool ok=false;
        each(d, D) ok |= !bad[v+d] && (!g[v] || g[v]==d);
        if(!bad[v] || !ok) return;
        int m=0;
        bad[v]=0,st[m++]=v;
        while(m){
            v=st[--m];
            cur--;
            each(d, D) if(bad[v+d] && (!g[v+d] || g[v+d] == -d)) bad[v+d]=0, st[m++]=v+d;
        }
    };
    FOR(i,1,n+1) FOR(j,1,n+1) go(i*N+j);

    FORR(i,0,q){
        ans[i] = cur;
        g[p[i]]=0;
        go(p[i]);
    }
    FOR(i,0,q) cout << ans[i] << '\n';
}
