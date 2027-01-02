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

const int N=1e5+5;
int p[N],d[N],x[N],c[N],w[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k=0; cin >> n;
    FOR(i,0,n) cin >> p[i];
    FOR(i,1,n){
        int a, b; cin >> a >> b;
        d[a]++,d[b]++;
        x[a]^=b,x[b]^=a;
    }
    FOR(i,2,n+1) k += w[i] = d[i]==1;
    FOR(i,0,k) c[p[i]]++;

    d[1]=0;
    FOR(i,2,n+1) for(int v = i; d[v]==1; v = x[v]){
        int u=x[v];
        c[u] += min(c[v],w[v]);
        w[u]+=w[v], x[u]^=v;
        d[v]--,d[u]--;
    }
    cout << c[1] << '\n';
}
