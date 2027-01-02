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

using lll = __int128;
const lll INF=(lll)1<<126;

ll ext(ll a,ll b,ll &x,ll &y){
    ll u=0, v=1;
    x=1,y=0;
    while(b){
        ll k=a/b;
        tie(a,b)=pll(b,a-k*b);
        tie(x,u)=pll(u,x-k*u);
        tie(y,v)=pll(v,y-k*v);
    }
    if(a < 0) a=-a,x=-x,y=-y;
    return a;
}

lll fl(lll a,lll b){
    return a/b-(a%b < 0);
}

void solve(){
    ll a, b, c, d, x, y, z, w; cin >> a >> b >> c >> d;
    ll g=ext(a,b,x,y);
    if(g != ext(c,d,z,w)){cout << "-1\n"; return;}
    if(!g){cout << "0\n"; return;}
    a/=g,b/=g,c/=g,d/=g;

    lll m[]={(lll)c*x+(lll)w*b, (lll)c*y-(lll)w*a, (lll)d*x-(lll)z*b, (lll)d*y+(lll)z*a};
    lll k[]={-(lll)c*b, (lll)c*a, -(lll)d*b, (lll)d*a};
    lll l=-INF, r=INF;
    FOR(i,0,4){
        if(k[i] > 0) l=max(l,-fl(m[i],k[i]));
        else if(k[i] < 0) r=min(r,fl(m[i],-k[i]));
        else if(m[i] < 0) r=-INF,l=INF;
    }
    if(l > r){cout << "-1\n"; return;}
    if(l==-INF) l=r;

    lll p=m[0]+m[1]+l*(k[0]+k[1]), q=m[2]+m[3]+l*(k[2]+k[3]);
    ll ans=-1;
    while(q){
        ans += p/q;
        p%=q;
        swap(p,q);
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
