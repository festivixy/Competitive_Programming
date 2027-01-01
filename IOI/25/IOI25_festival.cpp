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

const int M=(1<<18)-1, W[5]={0,0,12,9,8};  const ll C=1e15;

vi max_coupons(int A,vi p,vi t){
    int n = sz(p);
    vll a(n), b(n);
    FOR(i,0,n) a[i] = (t[i] == 1 ? (1LL<<36)+p[i] : (ll)p[i]*W[t[i]])<<18 | i;
    sort(all(a));

    vi r;
    ll x = A;
    int l=0;
    for(; l < n && 6*x >= (a[l]>>18); l++){
        int i = a[l]&M;
        x = min((x-p[i])*t[i], C);
        r.pb(i);
    }

    ll d[36]; fill(d, d+36, -1);
    d[0]=x;
    int m = l;
    for(; m < n; m++){
        int i = a[m]&M;
        if(t[i] == 1) break;
        FORR(j,0,34){
            ll c = (d[j]-p[i])*t[i];
            if(c > d[j+1]) d[j+1]=c, b[m] |= 1LL<<j;
        }
    }

    int q = m, u = 0, w = -1;
    ll c=0;
    FORR(j,0,34) if(d[j] >= 0){
        while(q < n && c+p[a[q]&M] <= d[j]) c += p[a[q++]&M];
        if(j+q > u+w){
            u=j, w=q;
        }
    }

    int k = sz(r);
    FORR(y,l,m) if(u && (b[y]>>(u-1)&1)) r.pb(a[y]&M), u--;
    reverse(r.begin()+k, r.end());
    FOR(y,m,w) r.pb(a[y]&M);
    return r;
}

__attribute__((weak)) int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k; cin >> n >> k;
    vi p(n), t(n);
    FOR(i,0,n) cin >> p[i] >> t[i];

    vi r = max_coupons(k, p, t);
    cout << sz(r) << '\n';
    each(x,r) cout << x<<' ';
    cout << '\n';
}