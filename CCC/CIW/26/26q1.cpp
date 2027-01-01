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

const int N = 2e5+5;
int a[N],d[6*N],q[6*N];  vi adj[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k; cin >> n >> m >> k;
    int l = 0, r=0;
    FOR(i, 1, n+1){
        cin >> a[i];
        if(!a[i]) d[6*i]=1, q[r++]=6*i;
    }
    while(m--){
        int u, v;cin >> u >> v;
        adj[u].pb(v), adj[v].pb(u);
    }

    while(l < r){
        int x = q[l++], j=x%6;
        each(y, adj[x/6]){
            int t = 6*y+j+(a[y] == j+1);
            if(d[t]) continue;
            d[t]=d[x]+1, q[r++]=t;
            if(t%6 == k){cout << d[x] << '\n'; return 0;}
        }
    }
}