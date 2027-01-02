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

const int N=1e5+5,P=1<<18,INF=1e9;
int a[N],b[N],c[N],d[N],id[2*N],st[N],t[2*P];

void solve(int z){
    int n; cin >> n;
    fill_n(t, 2*P, INF);
    FOR(i,1,n+1){
        cin >> a[i] >> b[i] >> c[i] >> d[i];
        id[b[i]]=i;
    }

    auto upd=[&](int x,int y){
        t[x += P]=y;
        while(x >>= 1) t[x]=min(t[2*x],t[2*x+1]);
    };
    auto get=[&](int x){
        int res=INF;
        for(x += P; x > 1; x >>= 1) if(x&1) res=min(res,t[x-1]);
        return res;
    };

    if(z==2){
        string ans(n,'1');
        FORR(i,1,n+1){
            if(get(c[i]) < d[i]) ans[i-1]='0';
            upd(a[i],b[i]);
        }
        cout << ans << '\n';
        return;
    }

    FOR(i,1,n+1) t[P+a[i]]=b[i];
    FORR(v,1,P) t[v]=min(t[2*v],t[2*v+1]);
    int m=0, cnt=0;
    FOR(i,1,n+1) if(t[P+a[i]] < INF){
        st[m++]=i;
        upd(a[i],INF);
        while(m){
            int v=st[m-1], y=get(c[v]);
            if(y < d[v]){
                st[m++]=id[y];
                upd(a[id[y]],INF);
            }else{
                m--;
                cout << v << " \n"[++cnt==n];
            }
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t, m; cin >> t >> m;
    while(t--) solve(m);
}
