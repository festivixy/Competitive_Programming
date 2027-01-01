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

const int P=1e9+7, S=1<<18;
int yc[N];
ll p2[N]/*,v[2][N]*/,t[2][2*S],g[2][2*S];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    FOR(i,1,n+1){
        int x; cin >> x >> yc[x];
    }
    p2[0]=1;
    FOR(i,1,n+2) p2[i] = p2[i-1]*2%P;
    FOR(y,1,n+1) t[0][S+y]=t[1][S+y]=p2[n-y+1];
    FORR(x,1,S) t[0][x]=(t[0][2*x]+t[0][2*x+1])%P, t[1][x]=(t[1][2*x]+t[1][2*x+1])%P, g[0][x]=g[1][x]=1;
    vector<vector<int>> cnt(/*n+1*/2, vector<int>(n+1));
    //FOR(a,1,n+1) FOR(b,1,n+1) cnt[a][b] = cnt[a-1][b]+cnt[a][b-1]-cnt[a-1][b-1]+(yc[a]==b);
    auto lo=[&](int k,int a,int b){
        return k ? a-cnt[a&1][n-b] : cnt[a&1][b];
    };
    auto up=[&](int k,int a,int b){
        return n-a-b+lo(k,a,b);
    };
    // t[v]=(t[2v]+t[2v+1])*g[v], tags never pushed
    auto upd=[&](int k,int a,int b,ll m){
        //int x=S+y;
        //t[k][x]=t[k][x]*m%P;
        int l=S+a, r=S+b+1;
        for(int x=l, y=r; x<y; x>>=1, y>>=1){
            if(x&1) t[k][x]=t[k][x]*m%P, g[k][x]=g[k][x]*m%P, x++;
            if(y&1) --y, t[k][y]=t[k][y]*m%P, g[k][y]=g[k][y]*m%P;
        }
        for(l>>=1; l; l>>=1) t[k][l]=(t[k][2*l]+t[k][2*l+1])*g[k][l]%P;
        for(r=(r-1)>>1; r; r>>=1) t[k][r]=(t[k][2*r]+t[k][2*r+1])*g[k][r]%P;
    };
    auto qry=[&](int k,int c){
        ll r=0, m=1;
        int x=1;
        for(int h=17; h>=0; h--){
            m=m*g[k][x]%P;
            x=2*x+(c>>h&1);
            if(x&1) r=(r+m*t[k][x-1])%P;
        }
        return (r+m*t[k][x])%P;
    };

    // s=sum_k 2(c_k+2^n-1), ans=n*2^{n+1}-s
    int s=0;
    FOR(a,0,n){
        //FOR(b,0,n+1) cnt[(a+1)&1][b] = cnt[a&1][b]+(b>=yc[a+1]);
        FOR(k,0,2)/* FOR(b,0,n)*/{
            //ll d=(p2[up(k,a,b)]-p2[up(k,a+1,b)]-p2[up(k,a,b+1)]+p2[up(k,a+1,b+1)]+2*P)%P;
            //s[k]=(s[k]+p2[lo(k,a,b)]*d)%P;
            int c=k ? n+1-yc[a+1] : yc[a+1];
            upd(k,1,c-1,(P+1)/2);
            //FOR(y,1,c+1) s[k]=(s[k]+v[k][y])%P;
            s=(s+qry(k,c))%P;
            upd(k,c,c,0);
            upd(k,c+1,n,2);
        }
    }
    //ll ans=((ll)n*p2[n+1]-2*(s[0]+s[1]))%P;
    //if(ans<0) ans += P;

    cout << ((ll)n*p2[n+1]-s)%P << '\n';
}