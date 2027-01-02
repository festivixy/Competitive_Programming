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
ll b[N],c[N],sb[N],sc[N],ans[N];
ll x[N],l[N],g[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    FOR(i,1,n+1){
        cin >> c[i] >> b[i];
        c[i] += b[i];
    }
    sort(b+1, b+n+1);
    sort(c+1, c+n+1);
    FOR(i,1,n+1) sb[i]=sb[i-1]+b[i], sc[i]=sc[i-1]+c[i];

    int i=n, j=n, m=0;
    FORR(k,0,n+1){
        for(; i && c[i] >= b[k]; i--){
            ll t=c[i];
            while(b[j] > t) j--;
            ll w=j*t-sb[j]-i*t+sc[i];
            if(m && l[m]==t) continue;
            while(m && (x[m+1]=(g[m]-w+l[m]-t-1)/(l[m]-t)) <= x[m]) m--;
            m++;
            if(m==1) x[1]=0;
            l[m]=t,g[m]=w;
        }
        while(m && x[m] > k) m--;
        ans[k]=-sb[k];
        if(m) ans[k] = max(ans[k],g[m]-k*l[m]);
    }
    while(q--){
        int k; cin >> k;
        cout << ans[k] << '\n';
    }
}
