#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=1005;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

char g[2][N];

void solve(){
    int n, m; cin >> n >> m;
    FOR(i,0,n) cin >> g[i&1];
    if(n == 2){
        int k = 0, par = 0, cnt = 0;
        FOR(j,0,m){
            k += g[0][j]&1;
            par ^= g[0][j]^g[1][j];
            cnt += g[0][j]&g[1][j]&1;
        }
        cout << (par&1 || (k&1 && !cnt) ? "NO" : "YES") << '\n';
        return;
    }
    cout << (n*m&1 ? "NO" : "YES") << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--) solve();
}