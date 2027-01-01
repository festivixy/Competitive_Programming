#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=1e5+5;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

int a[N],ev[2*N];

void solve(){
    int n, m, k; cin >> n >> m >> k;
    int tot = 0;
    FOR(i,0,n){
        FOR(j,0,k) cin >> a[j];
        sort(a, a+k);
        a[k]=2e9;
        int l = a[0], b = 0, r = 0;
        FOR(j,0,k){
            if(a[j+1] <= a[j]+1) continue;
            int len = a[j]-l+1;
            if(len > b) b = len, r = l;
            else if(len == b) r = 0;
            l = a[j+1];
        }
        if(r){
            ev[tot++]=2*r;
            ev[tot++] = 2*(r+b)-1;
        }
    }

    sort(ev, ev+tot);
    int cur = 0, ans = 0;
    FOR(i,0,tot) ans = max(ans, cur += ev[i]&1 ? -1 : 1);
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--) solve();
}