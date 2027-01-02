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

const int N=2e5+5,M=4e5+5;
int p[N],hd[N],nx[M],a[M],b[M];
ll c[N],ans[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; string t; cin >> n >> m >> t;
    t = " "+t;
    FOR(i,1,m+1){
        cin >> a[i] >> b[i];
        if(a[i] > b[i]) swap(a[i],b[i]);
        int k = t[a[i]]=='0' ? a[i] : t[b[i]]=='0' ? b[i] : n;
        nx[i]=hd[k], hd[k]=i;
    }

    iota(p, p+n+1, 0);
    auto fnd=[&](int x){
        while(p[x] != x) x = p[x] = p[p[x]];
        return x;
    };
    ll cur=0;
    FORR(i,1,n+1){
        for(int e = hd[i]; e; e = nx[e]){
            int x=fnd(a[e]), y=fnd(b[e]);
            if(x==y) continue;
            cur += c[x]*c[y];
            c[x]+=c[y],p[y]=x;
        }
        cur += c[fnd(i)]++;
        ans[i]=cur;
    }
    FOR(i,1,n+1) cout << ans[i] << '\n';
}
