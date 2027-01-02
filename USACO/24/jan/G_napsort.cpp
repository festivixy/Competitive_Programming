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
ll a[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n) cin >> a[i];
    sort(a, a+n, greater<ll>());

    auto ok=[&](ll b){
        ll t=b*(b+1)/2;
        if(a[0] <= t) return true;
        int c=0;
        FOR(i,0,b){
            while(c < n && a[c] >= t-i*(i+1ll)/2) c++;
            if(c <= i+1) return true;
        }
        return false;
    };
    ll l=1, r=n;
    while(l < r){
        ll m=(l+r)/2;
        if(ok(m)) r=m;
        else l=m+1;
    }
    cout << min(a[0],l*(l+1)/2) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
