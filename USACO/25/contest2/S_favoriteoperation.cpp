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
int a[2*N];

void solve(){
    int n, m; cin >> n >> m;
    FOR(i,0,n){
        cin >> a[i];
        a[i] %= m;
    }
    sort(a, a+n);
    FOR(i,0,n) a[i+n]=a[i]+m;

    int h=n/2;
    ll cur=0;
    FOR(i,0,h) cur += a[n-1-i]-a[i];
    ll ans=cur;
    FOR(i,0,n){
        cur += 2ll*a[i]+m-a[i+h]-a[i+n-h];
        ans = min(ans,cur);
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin >> t;
    while(t--) solve();
}
