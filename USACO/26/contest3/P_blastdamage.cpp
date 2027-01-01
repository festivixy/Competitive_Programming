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
int a[N],b[N],o[N],m;

void solve(){
    int n; cin >> n;
    FOR(i,1,n+1) cin >> a[i];
    a[n+1] = b[1] = 0;

    ll ans=0;
    int l = 0, r = n;
    FOR(i, 1, n+2){
        int d = a[i]-b[i-1]-b[i];
        b[i+1] = 0;
        if(d > 0){
            if(d <= a[i+1]) b[i+1]=d;
            else{
                if(i != n-1) b[i+1] = a[i+1];
                b[i] += d-b[i+1];
            }
        }
        if(b[i-1]){
            ans += b[i-1];
            if(a[i-1]-b[i-1]-b[i-2]-b[i]) o[l++] = i-1;
            else o[--r]=i-1;
        }
    }

    cout << ans << '\n';
    if(!m) return;
    cout << l+n-r << '\n';
    FOR(j,0,n) if(j < l || j >= r) cout << o[j]<<' ' << b[o[j]] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t >> m;
    while(t--) solve();
}