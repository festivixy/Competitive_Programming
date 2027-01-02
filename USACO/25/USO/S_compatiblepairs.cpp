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
pll a[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, x, y; cin >> n >> x >> y;
    FOR(i,0,n) cin >> a[i].s >> a[i].f;
    sort(a, a+n);

    ll ans=0;
    for(int l = 0, r = n-1; l <= r; ){
        int i = x+y-4*a[l].f > 4*a[r].f-x-y ? l++ : r--;
        for(ll z : {x-a[i].f, y-a[i].f}){
            int j=lower_bound(a, a+n, pll(z,0))-a;
            if(j==n || a[j].f != z) continue;
            ll c = i==j ? a[i].s/2 : min(a[i].s,a[j].s);
            ans += c;
            a[i].s -= c,a[j].s -= c;
        }
    }
    cout << ans << '\n';
}
