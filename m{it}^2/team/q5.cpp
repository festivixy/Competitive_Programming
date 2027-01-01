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

int f[N],d[N],vis[N]={-1};

void solve(){
    int k; cin >> k;
    FOR(s,1,k+1){
        cin >> f[s];
        vis[s] = 0;
    }
    FOR(s,1,k+1) cin >> d[s];

    int res = 0;
    FOR(s,1,k+1){
        int v = s;
        for(; !vis[v]; v = d[v] == d[f[v]] ? f[v] : 0) vis[v]=s;
        if(vis[v] == s) res |= 1<<(d[v]>0);
    }
    cout << (res == 3 ? "NO" : "YES") << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--) solve();
}