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
int u[3][N];
ll a[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n){
        int x, y, z; cin >> x >> y >> z;
        int b[3]={y,x,x+y}, r=z/2, h=(z+1)/2%6, k=h%3;
        FOR(j,0,3) u[j][i] = b[j]-((r+2*j%3)%6>2);
        a[i] = (((ll)k<<22|b[k])<<20 | ((k ? y : x)+1-(h>2)))<<1 | (u[k][i]==b[k]);
    }

    ll ans = (ll)n*(n-1)/2;
    FOR(j,0,3){
        sort(u[j], u[j]+n);
        FOR(i,0,n) ans += 2LL*u[j][i]*(2*i-n+1);
    }

    sort(a, a+n);
    int c[2]={0,0}, m=0, t=0;
    FOR(i,0,n){
        int o = a[i]&1;
        if(!i || a[i]>>21 != a[i-1]>>21){
            int k = a[i]>>43, v = (a[i]>>21)&((1<<22)-1);
            t = lower_bound(u[k], u[k]+n, v)-u[k];
            c[0]=c[1]=0;
        }
        if(!i || a[i]>>1 != a[i-1]>>1) m = 0;
        ans += c[!o]-m-(o ? t : n-t);
        c[o]++; m++;
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}