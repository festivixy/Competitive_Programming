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

const int N=4e4+5,B=1<<16;
const ll INF=3e18;
using mat = array<array<ll,5>,5>;
mat t[2*B];
array<ll,4> a[N];
const int C[]={0,1,2,1,2};
const int G[3][5]={{1,2,4,8,16},{3,0,0,5,2},{24,3,5,8,16}};

mat mul(const mat &x,const mat &y){
    mat z;
    FOR(i,0,5){
        z[i].fill(INF);
        FOR(k,0,5) FOR(j,0,5) z[i][j]=min(z[i][j],x[i][k]+y[k][j]);
    }
    return z;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll m; int n, k; cin >> m >> n >> k;
    n += k;
    FOR(i,0,n){
        ll l, r; cin >> l >> r;
        a[i]={l%m, i < n-k ? 1 : 2, l/m, r/m+1};
    }
    sort(a, a+n);

    auto put=[&](int i,int z){
        ll w = i >= n ? 0 : i==n-1 ? a[0][0]+m-a[i][0] : a[i+1][0]-a[i][0];
        FOR(x,0,5) FOR(y,0,5) t[B+i][x][y] = G[z][x]>>y&1 ? C[y]*w : INF;
    };
    FOR(i,0,B) put(i,0);
    FORR(v,1,B) t[v]=mul(t[2*v],t[2*v+1]);

    vector<array<ll,3>> e;
    FOR(i,0,n){
        e.pb({a[i][2],i,a[i][1]});
        e.pb({a[i][3],i,0});
    }
    sort(all(e));

    array<ll,5> v={0,INF,INF,INF,INF};
    FOR(i,0,sz(e)-1){
        put(e[i][1],e[i][2]);
        for(int x = (B+e[i][1])/2; x; x /= 2) t[x]=mul(t[2*x],t[2*x+1]);

        ll c=e[i+1][0]-e[i][0];
        mat p=t[1];
        while(c){
            if(c&1){
                array<ll,5> u;
                u.fill(INF);
                FOR(x,0,5) FOR(y,0,5) u[y]=min(u[y],v[x]+p[x][y]);
                v=u;
            }
            if(c >>= 1) p=mul(p,p);
        }
    }
    cout << v[0] << '\n';
}
