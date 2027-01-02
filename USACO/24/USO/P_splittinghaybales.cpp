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

const int N=4e5+5,B=18;
int n,a[N],o[N],id[N],up[B][N];
ll p[N],q[N],v[N];

struct st{ int k,j,c; ll x; };

st go(int i,ll x){
    int k=lower_bound(p+i, p+n+1, p[i-1]+max(x,1-x))-p, j=n+1, c = x > 0 ? -1 : 1;
    if(k > n) return {k,j,c,x};
    x += c*(p[k]-p[i-1]);
    if(k&1) c=-c;
    FOR(z,1,3){
        int l=0, r=max(0,(n-k-z+2)/2);
        bool w = c*((k+z)%2 ? -1 : 1) < 0;
        while(l < r){
            int m=(l+r)/2, e=k+z+2*m;
            if((x+c*(q[e]-q[k]) > 0)==w) r=m;
            else l=m+1;
        }
        j=min(j,k+z+2*l);
    }
    return {k,j,c,x};
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m=1, t; cin >> n;
    FOR(i,1,n+1){
        cin >> a[i];
        p[i]=p[i-1]+a[i], q[i]=q[i-1]+(i&1 ? -a[i] : a[i]);
        int w = i > 1 ? a[i-1]-a[i] : 0;
        o[i]=m+w-1;
        FOR(y,1-w,w+1) v[m]=y, id[m++]=i;
    }
    id[0]=n+1;

    auto nx=[&](int i,ll x){
        if(i > n) return 0;
        auto [k, j, c, y]=go(i,x);
        return j > n ? 0 : int(o[j]+y+c*(q[j]-q[k]));
    };
    FORR(i,1,m){
        up[0][i]=nx(id[i]+1,v[i]);
        FOR(j,1,B) up[j][i]=up[j-1][up[j-1][i]];
    }

    cin >> t;
    while(t--){
        int l, r; ll x; cin >> l >> r >> x;
        int u=nx(l,x);
        if(id[u] <= r){
            FORR(j,0,B) if(id[up[j][u]] <= r) u=up[j][u];
            l=id[u]+1, x=v[u];
        }
        if(l <= r){
            auto [k, j, c, y]=go(l,x);
            x = r < k ? x+(x > 0 ? -1 : 1)*(p[r]-p[l-1]) : y+c*(q[r]-q[k]);
        }
        cout << x << '\n';
    }
}
