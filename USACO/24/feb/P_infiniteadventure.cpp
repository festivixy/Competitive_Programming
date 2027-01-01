#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=1e5+5;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

const ll INF=2e18;
int T[N],base[N],own[N],nxt[N],jw[N],ew[N],up[17][N];
ll jd[N],ed[N],cyc[N],sm[17][N];
char col[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q; cin >> n >> q;
    FOR(i,1,n+1) cin >> T[i];
    //FOR(u,2,n+1) base[u]=base[u-1]+T[u-1];
    vector<int> ord(n);
    iota(all(ord),1);
    sort(all(ord),[&](int a,int b){
        return T[a]<T[b];
    });
    int S=0;
    for(int u:ord){
        base[u]=S;
        FOR(r,0,T[u]) own[S+r]=u;
        S += T[u];
    }
    FOR(u,1,n+1) FOR(j,0,T[u]) cin >> nxt[base[u]+j];

    // jw/jd: first arrival at period >= T[u], fixed by day mod T[u]
    // ew/ed: first upward exit along the same-period J chain, INF into a cycle
    vector<int> pa;
    for(int a=0, b; a<S; a=b){
        for(b=a; b<S && T[own[b]] == T[own[a]]; b++);
        FOR(s,a,b){
            int u=own[s], r=s-base[u], v=nxt[s];
            ll d=1;
            while(T[v] < T[u] && d < INF){
                int x=base[v]+((r+d)&(T[v]-1));
                d=min(INF, d+ed[x]), v=ew[x];
            }
            jw[s]=v, jd[s]=sm[0][s]=d;
            up[0][s] = d < INF && T[v] == T[u] ? base[v]+((r+d)&(T[u]-1)) : -1;
        }
        FOR(s,a,b) if(!col[s]){
            int x=s;
            while(x >= 0 && !col[x]) col[x]=1, pa.push_back(x), x=up[0][x];
            if(x >= 0 && col[x] == 1){
                ll c=0;
                int i=sz(pa);
                //while(pa[--i] != x);
                do c=min(INF, c+sm[0][pa[--i]]); while(pa[i] != x);
                FOR(j,i,sz(pa)) cyc[pa[j]]=c, ed[pa[j]]=INF, col[pa[j]]=2;
                pa.resize(i);
            }
            while(sz(pa)){
                int y=pa.back(), z=up[0][y];
                pa.pop_back();
                if(z < 0) ew[y]=jw[y], ed[y]=jd[y];
                else ew[y]=ew[z], ed[y]=min(INF, jd[y]+ed[z]);
                col[y]=2;
            }
        }
    }
    FOR(k,1,17) FOR(s,0,S){
        int z=up[k-1][s];
        up[k][s] = z < 0 ? -1 : up[k-1][z];
        if(z >= 0) sm[k][s]=min(INF, sm[k-1][s]+sm[k-1][z]);
    }
    auto lift=[&](int &s,ll &rem,ll &t){
        FORR(k,0,17) if(up[k][s] >= 0 && sm[k][s] <= rem){
            rem -= sm[k][s], t += sm[k][s], s=up[k][s];
        }
    };

    while(q--){
        int u; ll t, rem; cin >> u >> t >> rem;
        //while(rem--) u=nxt[base[u]+(t&(T[u]-1))], t++;
        while(1){
            int s=base[u]+(t&(T[u]-1));
            lift(s,rem,t);
            if(cyc[s] && rem >= cyc[s]){
                t += rem-rem%cyc[s], rem %= cyc[s];
                lift(s,rem,t);
            }
            u=own[s];
            if(jd[s] <= rem){
                t += jd[s], rem -= jd[s], u=jw[s];
                continue;
            }
            if(!rem) break;
            u=nxt[s], t++, rem--;
        }
        cout << u << '\n';
    }
}