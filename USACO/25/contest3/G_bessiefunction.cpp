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
int a[N],deg[N];
ll x[N],y[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,1,n+1){
        cin >> a[i];
        deg[a[i]]++;
    }
    FOR(i,1,n+1){
        cin >> x[i];
        if(a[i]==i) x[i]=0;
    }

    FOR(i,1,n+1) for(int v = i, u; !deg[v]; v = u){
        u=a[v];
        x[u] += min(x[v],y[v]),y[u] += x[v];
        deg[v]=-1;
        deg[u]--;
    }

    ll ans=0;
    FOR(i,1,n+1) if(deg[i] > 0){
        ll p=x[i], q=1e18, l=1e18, r=y[i];
        deg[i]=0;
        for(int v = a[i]; v != i; v = a[v]){
            tie(p,q)=pll(min(p,q)+x[v],p+y[v]);
            tie(l,r)=pll(min(l,r)+x[v],l+y[v]);
            deg[v]=0;
        }
        ans += min({p,q,l});
    }
    cout << ans << '\n';
}
