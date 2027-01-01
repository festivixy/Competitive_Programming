#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=2e5+5;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

int p[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n+1) p[i] = 0;
    int u = 0, w = 0;
    FOR(i,1,n+1){
        int x;cin >> x;
        int k = abs(x);
        if(p[k]) u = abs(p[k]), w=i;
        p[k] = x>0 ? i : -i;
    }
    if(p[0]){cout << "1 " << -p[0] << '\n'; return;}
    if(u){cout << "2 " << u << ' ' << w << '\n'; return;}

    for(int k = 3; k <= n; k++){
        if((p[k]^p[k-1]) >= 0) continue;
        int b = abs(p[k-1]), c = abs(p[k]);
        if((p[k-1]^p[1]) >= 0){cout << "3 " << abs(p[1]) << ' ' << b << ' ' << c << '\n'; return;}
        if(k > 3){cout << "4 " << abs(p[1]) << ' ' << abs(p[2]) << ' ' << b << ' ' << c << '\n'; return;}
    }
    cout << -1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--) solve();
}