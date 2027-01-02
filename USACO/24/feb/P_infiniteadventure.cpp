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

const int N=1e5+5,B=60;
const ll D=1e18;
int T[N],b[N],c[N],id[N],to[N],up[B][N];
ll len[N],w[B][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, m=0; cin >> n >> q;
    FOR(i,1,n+1) cin >> T[i];
    FOR(i,1,n+1){
        b[i]=m;
        FOR(j,0,T[i]) cin >> c[m], id[m++]=i;
    }

    auto go=[&](int v,ll &t,ll &d,int z){
        while(T[v] < z){
            int x=b[v]+(t&(T[v]-1));
            FORR(j,0,B) if(w[j][x] <= d) d-=w[j][x], t+=w[j][x], x=up[j][x];
            if(len[x] > d) return ~x;
            d-=len[x], t+=len[x], v=to[x];
        }
        return v;
    };
    for(int z = 1; z < N; z *= 2){
        FOR(x,0,m) if(T[id[x]]==z){
            ll t=x-b[id[x]]+1, d=D-1;
            int v=go(c[x],t,d,z);
            len[x]=w[0][x]=2*D;
            if(v < 0) continue;
            to[x]=v, len[x]=D-d;
            if(T[v]==z) up[0][x]=b[v]+(t&(z-1)), w[0][x]=len[x];
        }
        FOR(j,1,B) FOR(x,0,m) if(T[id[x]]==z){
            int y=up[j-1][x];
            up[j][x]=up[j-1][y];
            w[j][x]=min(2*D,w[j-1][x]+w[j-1][y]);
        }
    }

    while(q--){
        int v; ll t, d; cin >> v >> t >> d;
        while(true){
            int x=~go(v,t,d,N);
            if(!d){
                cout << id[x] << '\n';
                break;
            }
            v=c[x],t++,d--;
        }
    }
}
