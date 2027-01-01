#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=5e5+5;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

const int P=1e9+7;
int a[N];
ll dp[1<<20][21],inv[21];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k; cin >> n >> k;
    FOR(i,0,n){
        cin >> a[i];
        dp[a[i]][0] += 1+((ll)__builtin_popcount(a[i])<<32);
    }
    inv[1]=1;
    FOR(i,2,21) inv[i] = (P-(P/i)*inv[P%i]%P)%P;

    // dp[c][j] = sum over |b&c|=j of cnt (low 32) | cnt*|b| (high 32)
    FOR(i,0,k) for(int s = 0; s < 1<<k; s += 2<<i) for(int m = s; m < s+(1<<i); m++){
        ll *lo=dp[m], *hi=dp[m|1<<i], t[21];
        FOR(j,0,i+1) t[j]=hi[j];
        hi[0]=lo[0];
        FOR(j,1,i+2) hi[j]=lo[j]+t[j-1];
        FOR(j,0,i+1) lo[j] += t[j];
    }

    FOR(i,0,n){
        int c=((1<<k)-1)^a[i], p=__builtin_popcount(a[i]);
        ll res=0;
        FOR(j,0,k-p+1) res=(res+((dp[c][j]>>32)-j*(dp[c][j]&0xffffffff))%P*inv[p+j])%P;
        cout << res << '\n';
    }
}