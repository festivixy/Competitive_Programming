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

const int N=2e5+5;
array<int,3> a[2][N];
int to[2][N],len[2][N],o[N],c[N];
ll d[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p; cin >> n >> p;
    FOR(i,0,p){
        int x, y; cin >> x >> y;
        a[0][i]={x,y,i}, a[1][i]={y,x,i};
    }
    FOR(t,0,2){
        sort(a[t], a[t]+p);
        for(int i = 0; i < p; i += 2){
            auto [x, y, u]=a[t][i];
            auto [z, w, v]=a[t][i+1];
            to[t][u]=v, to[t][v]=u;
            len[t][u]=len[t][v]=w-y;
        }
    }
    for(int i = 0, u = 0; i < p; i++){
        o[u]=i;
        d[i+1]=d[i]+len[i&1][u];
        u=to[i&1][u];
    }

    auto loc=[&](int x,int y){
        FOR(t,0,2){
            int i=upper_bound(a[t], a[t]+p, array<int,3>{x,y,p})-a[t]-1;
            if(i >= 0 && a[t][i][0]==x && (i%2==0 || a[t][i][1]==y)){
                int u=a[t][i][2], v=to[t][u], k=y-a[t][i][1];
                if(!k || o[v]==(o[u]+1)%p) return d[o[u]]+k;
                return d[o[v]]+len[t][u]-k;
            }
            swap(x,y);
        }
        return 0ll;
    };
    while(n--){
        int x, y, z, w; cin >> x >> y >> z >> w;
        ll l=loc(x,y), r=loc(z,w);
        if(l > r) swap(l,r);
        if(2*(r-l) < d[p]) c[lower_bound(d, d+p, l)-d]++, c[upper_bound(d, d+p, r)-d]--;
        else c[0]++, c[upper_bound(d, d+p, l)-d]--, c[lower_bound(d, d+p, r)-d]++, c[p]--;
    }
    FOR(i,1,p) c[i]+=c[i-1];
    FOR(i,0,p) cout << c[o[i]] << '\n';
}
