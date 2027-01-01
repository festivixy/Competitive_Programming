#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=5005;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

const int P=1e9+7;
ll f[N][N],ans[N];
int pre[N],inv[N];
int A[N][N],B[N][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    FOR(i,1,n+1){
        cin >> pre[i];
        pre[i] += pre[i-1];
    }
    inv[1]=1;
    FOR(i,2,n+1) inv[i] = (P-(ll)(P/i)*inv[P%i]%P)%P;

    f[1][n]=1;
    // A[l][r]=sum_{r'>=r} f[l][r']/(r'-l), B[r][x]=sum_{l'<=x} f[l'][r]/(r-l')
    //for(int len = n; len > 1; len--){
    for(int len = n; len; len--){
        FOR(l,1,n-len+2){
            int r=l+len-1;
            //if(!f[l][r]) continue;
            int rp=lower_bound(pre+r+1,pre+n+1,2*pre[r]-pre[l-1])-pre-1;
            int lp=lower_bound(pre,pre+l,2*pre[l-1]-pre[r])-pre;
            f[l][r] = (f[l][r]+A[l][r+1]-A[l][rp+1]+B[r][l-1]-B[r][lp])%P;
            if(f[l][r]<0) f[l][r] += P;
            ll g=f[l][r]*inv[len-1]%P;
            //FOR(k,l,r){
            //    if(pre[k]-pre[l-1] > pre[r]-pre[k]) f[l][k] = (f[l][k]+g)%P;
            //    else f[k+1][r] = (f[k+1][r]+g)%P;
            //}
            A[l][r] = (A[l][r+1]+g)%P;
            B[r][l]=(B[r][l-1]+g)%P;
        }
    }
    FOR(i,1,n+1) ans[i]=f[i][i];

    FOR(i,1,n+1) cout << ans[i] << '\n';
}