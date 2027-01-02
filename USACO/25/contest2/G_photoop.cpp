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

const int N=3.5e6,I=1e7;
int cnt[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t, a, b; cin >> n >> t >> a >> b;
    map<int,array<int,3>> p;
    p[0]={0,0,0}, p[I]={I,I,I};
    auto upd=[&](auto l,auto r,int d){
        ll x=clamp(a,l->s[0],r->f), y=clamp(b,l->s[2],r->s[1]);
        cnt[abs(a-x)+abs(b-y)+(ll)sqrt(x*x+y*y)] += d;
    };
    upd(p.begin(),next(p.begin()),1);

    int z=0, ans=0;
    FOR(i,0,n+1){
        int w=t, x, y;
        if(i < n) cin >> w >> x >> y;
        for(; z < w; z++){
            while(!cnt[ans]) ans++;
            cout << ans << '\n';
        }
        if(i==n) break;

        auto r=p.lower_bound(x), l=prev(r);
        upd(l,r,-1);
        int xl=x, xr=x, yl=y, yr=y;
        auto mrg=[&](auto j){
            xl=min(xl,j->f), xr=max(xr,j->s[0]);
            yl=min(yl,j->s[1]), yr=max(yr,j->s[2]);
            p.erase(j);
        };
        while(l->s[0] > xl || l->s[2] > yl){
            auto j=prev(l);
            upd(j,l,-1);
            mrg(l);
            l=j;
        }
        while(r->f < xr || r->s[1] < yr){
            auto j=next(r);
            upd(r,j,-1);
            mrg(r);
            r=j;
        }
        p[xl]={xr,yl,yr};
        upd(l,next(l),1),upd(next(l),r,1);
    }
}
