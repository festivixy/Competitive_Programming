#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=305;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

const int B=2e6;
int a[N],v[N],c[8],x[8],y[8],sm[128],f[N][128],w[N][128][N];
bool st[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k; cin >> n >> k;
    FOR(i,1,n+1) cin >> a[i];
    FOR(i,0,k){
        int j; cin >> j;
        st[j]=1;
    }
    //vector<int> fr, v;
    //FOR(i,1,n+1) if(!st[i]) fr.push_back(i), v.push_back(a[i]);
    //sort(all(v));
    st[0]=st[n+1]=1, a[0]=a[n+1]=B;
    // segment = sum S + min(L,R) + hi-lo, sentinel ends add B each
    int m=0, g=0, ans=-2*B;
    for(int l=0, r; l <= n; l=r){
        for(r = l+1; !st[r]; r++);
        int lo=min(a[l],a[r]), hi=max(a[l],a[r]);
        ans += lo;
        if(r-l == 1){ans += hi-lo; continue;}
        x[g]=lo, y[g]=hi, c[g++]=r-l-1;
        FOR(j,l+1,r) v[++m]=a[j], ans += a[j];
    }
    sort(v+1,v+m+1);
    FOR(s,1,1<<g) sm[s] = sm[s&(s-1)]+c[__builtin_ctz(s)];

    //ll ans=LLONG_MAX;
    //do{
    //    FOR(i,0,sz(fr)) a[fr[i]]=v[i];
    //    ll cur=0;
    //    FOR(i,1,n) cur+=max(a[i],a[i+1]);
    //    ans=min(ans,cur);
    //}while(next_permutation(all(v)));
    // f[p][s]: v[p..p+sm[s]) split non-crossing into s; w: plus t wildcards between blocks
    FORR(p,1,m+1){
        FOR(s,1,1<<g){
            if(p+sm[s]-1 > m) continue;
            int r=INT_MAX;
            FOR(j,0,g) if(s>>j&1){
                int o=s^(1<<j)/*, e=p+c[j]-1*/;
                //r=min(r, max(y[j],v[e])-min(x[j],v[p])+f[e+1][o]);
                if(c[j] == 1){
                    r=min(r, max(y[j],v[p])-min(x[j],v[p])+f[p+1][o]);
                    continue;
                }
                for(int q=o; ; q=(q-1)&o){
                    int e=p+sm[q]+c[j]-1;
                    r=min(r, max(y[j],v[e])-min(x[j],v[p])+w[p+1][q][c[j]-2]+f[e+1][o^q]);
                    if(!q) break;
                }
            }
            f[p][s]=r;
        }
        FOR(s,1,1<<g){
            int tm=m-p+2-sm[s], *cur=w[p][s];
            FOR(t,0,tm) cur[t] = t ? w[p+1][s][t-1] : INT_MAX;
            for(int q=s; q; q=(q-1)&s){
                int fq=f[p][q], *nx=w[p+sm[q]][s^q];
                FOR(t,0,tm) cur[t]=min(cur[t], fq+nx[t]);
            }
        }
    }

    cout << ans+f[1][(1<<g)-1] << '\n';
}