#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=3e5+5;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

int a[N],b[N],d[N];
ll e[N];

void solve(){
    int n; cin >> n;
    FOR(i,1,n+1) d[i] = 0;
    FOR(i,1,n+1){
        cin >> a[i] >> b[i];
        d[a[i]]++, d[b[i]]++;
        e[i] = (ll)min(a[i],b[i])<<20|max(a[i],b[i]);
    }
    sort(e+1, e+n+1);
    e[0] = e[n+1] = 0;

    int m = 0;
    FOR(i,1,n+1){
        if(e[i] == e[i-1] || e[i] == e[i+1]) continue;
        int x = e[i]>>20, y = e[i]&1048575;
        if(d[x]+d[y] != n-1) continue;
        if(a[x] == y || b[x] == y || a[y] == x || b[y] == x) continue;
        e[++m]=e[i];
    }
    cout << m << '\n';
    FOR(i,1,m+1) cout << (e[i]>>20) << ' ' << (e[i]&1048575) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--) solve();
}