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

const int N=2005,P=1e9+7;
int n,k,q[4][N],c[N/2][N/2],pw[N/2];

int C(int a,int b){
    return b<0 || b>a ? 0 : c[a][b];
}

ll go(int *p,int x){
    if(x == n-1) return 1;
    if(p[0] >= 0 && p[0] != x+1) return 0;
    int o=x&1, m = o ? k-1 : (n-1-x)/2-1, cnt=1, pre=0;
    int a[2]={}; ll w[2]={1};
    FOR(j,1,m+1){
        int y=p[k+j], z=p[j], t=0, b[2];
        ll u[2];
        if(y<0 && z<0) continue;
        FOR(e,0,2){
            int d = e && !o ? -1 : 1, h = y<0 ? z-d : y;
            if(z >= 0 && z != h+d) continue;
            int i = !e ? h-x : o ? h+2 : n+1-h;
            if(i&1 || i<2 || i > 2*j) continue;
            i = e ? j-i/2 : i/2;
            ll res=0;
            FOR(l,0,cnt) res += w[l]*C(j-1-pre, i-!e-a[l]);
            if(res) b[t]=i, u[t++]=res%P;
        }
        if(!t) return 0;
        cnt=t,pre=j;
        FOR(l,0,t) a[l]=b[l], w[l]=u[l];
    }

    int y = o ? p[2*k] : p[k+m+1], i=(n-2-x)/2;
    if(o){
        if(y >= 0 && y != x-1) return 0;
    }else if(y >= 0){
        if((y-x)&1) return 0;
        i = (y-x)/2-1;
    }
    ll res=0;
    FOR(l,0,cnt) res += w[l]*(o || y>=0 ? C(m-pre, i-a[l]) : pw[m-pre]);
    return res%P;
}

void solve(){
    int m; cin >> m;
    FOR(z,0,4) fill_n(q[z], n, -1);
    FOR(l,0,m){
        int i, j; cin >> i >> j;
        q[0][j] = q[2][n-1-j] = i;
        q[1][n-1-j] = q[3][j] = n-1-i;
    }

    ll ans=0;
    if(n%2==0){
        for(int z = 0; z < 4; z += 3){
            bool ok=true;
            FOR(i,0,n) ok &= q[z][i] < 0 || q[z][i] == (i<k ? 2*i+1 : 2*(i-k));
            ans += ok;
        }
        cout << ans << '\n';
        return;
    }
    FOR(x,0,n) if(q[0][k] < 0 || q[0][k] == x){
        for(int z = 0; z < 4; z += 2) ans += x&1 ? go(q[z],x) : go(q[z],x)*go(q[z+1],n-1-x)%P;
    }
    cout << ans%P << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t >> n;
    k=n/2;
    FOR(i,0,k+1){
        c[i][0]=1,pw[i] = i ? 2*pw[i-1]%P : 1;
        FOR(j,1,i+1) c[i][j] = (c[i-1][j-1]+c[i-1][j])%P;
    }
    while(t--) solve();
}
