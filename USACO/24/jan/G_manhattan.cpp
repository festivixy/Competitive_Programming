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

const int INF=2.1e9;
vi a[2],b[2],r[2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    while(n--){
        char t; int c; cin >> t >> c;
        a[t=='H'].pb(c);
    }
    FOR(t,0,2){
        a[t].pb(INF),a[t].pb(INF+1);
        sort(all(a[t]));
        FOR(i,0,sz(a[t])){
            if(!i || (a[t][i]^a[t][i-1])&1) b[t].pb(a[t][i]);
            r[t].pb(sz(b[t])-1);
        }
    }

    auto nx=[&](int t,int x,int p){
        int i=upper_bound(all(a[t]),x)-a[t].begin(), k=r[t][i];
        if((a[t][i]^p)&1) return pii(b[t][k+1],k+1);
        return pii(a[t][i],k);
    };
    while(q--){
        int x, y, d, k; cin >> x >> y >> d;
        int i=lower_bound(all(a[0]),x)-a[0].begin();
        if(a[0][i]==x) k=r[0][i];
        else{
            auto [z, j]=nx(0,x,x);
            if(z-x > d){
                cout << x+d << ' ' << y << '\n';
                continue;
            }
            d-=z-x, x=z, k=j;
        }
        auto [z, l]=nx(1,y,y+1);
        if(z-y > d){
            cout << x << ' ' << y+d << '\n';
            continue;
        }
        d-=z-y, y=z;

        int lo=0, hi=min(sz(b[0])-k,sz(b[1])-l)-1;
        while(lo < hi){
            int m=(lo+hi+1)/2;
            if((ll)b[0][k+m]-x+b[1][l+m]-y <= d) lo=m;
            else hi=m-1;
        }
        if(lo){
            d -= b[0][k+lo]-x+b[1][l+lo]-y;
            x=b[0][k+lo], y=b[1][l+lo];
        }
        int w=b[0][k+lo+1];
        if(w-x <= d) y+=d-(w-x), x=w;
        else x+=d;
        cout << x << ' ' << y << '\n';
    }
}
