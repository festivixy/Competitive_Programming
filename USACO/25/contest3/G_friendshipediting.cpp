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

const int N=1<<16;
int g[16],w[N],d[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    FOR(i,0,m){
        int a, b; cin >> a >> b;
        a--,b--;
        g[a] |= 1<<b,g[b] |= 1<<a;
    }

    FOR(x,1,1<<n){
        int y=x&(x-1), c=__builtin_popcount(y);
        w[x] = w[y]+2*__builtin_popcount(g[__builtin_ctz(x)]&x)-c;
        d[x]=1e9;
        for(int t = y; ; t = (t-1)&y){
            d[x] = min(d[x],w[x^t]+d[t]);
            if(!t) break;
        }
    }
    cout << n*(n-1)/2-m+d[(1<<n)-1] << '\n';
}
