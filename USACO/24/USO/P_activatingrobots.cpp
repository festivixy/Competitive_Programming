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
ll a[N],c[20],d[1<<19][20];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, R, n, K; cin >> L >> R >> n >> K;
    FOR(i,0,n) cin >> a[i];
    sort(a, a+n);

    ll g=L/R;
    FOR(i,1,R){
        c[i]=((R-i)*g*K+K)/(K+1);
        if(K > 1) c[i] = min(c[i],(i*g*K+K-2)/(K-1));
    }

    ll ans=4e18;
    FOR(x,0,1<<(R-1)) FOR(i,1,R) if(!(x>>(i-1)&1)){
        ll t = x ? 4e18 : c[i];
        FOR(j,1,R) if(x>>(j-1)&1) t = min(t,d[x][j]+c[(i-j+R)%R]);

        ll p=(t+K-1)/K+i*g, r=p%L;
        int k=lower_bound(a, a+n, r)-a;
        p += (k < n ? a[k] : a[0]+L)-r;
        int y=x|1<<(i-1);
        d[y][i]=(p-i*g)*K;
        if(y==(1<<(R-1))-1) ans=min(ans,d[y][i]);
    }
    cout << ans << '\n';
}
