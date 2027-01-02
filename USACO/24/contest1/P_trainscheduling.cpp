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

const int N=5005;
const ll INF=4e18;
struct st{ ll v,t; int d,q[2]; };
st a[N],l[N];
ll t[2][N],w[2][N],b[2][2][N];
int n[2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m; ll T; cin >> m >> T;
    vector<pair<ll,int>> e(m);
    each(x, e){
        char c; cin >> c >> x.f;
        x.s = c=='B';
    }
    sort(all(e));
    for(auto [x, d] : e){
        int k=n[d]++;
        t[d][k]=x, w[d][k+1]=w[d][k]+x;
    }

    ll ans = n[0] && n[1] ? INF : 0;
    fill_n(b[0][0], 4*N, INF);
    FOR(z,0,2) FOR(d,0,2) b[z][d][0]=0;

    auto cnt=[&](int d,ll x){
        return int(upper_bound(t[d], t[d]+n[d], x)-t[d]);
    };
    auto add=[&](int z,const st &x){
        if(x.v >= INF) return;
        int c=x.q[!x.d];
        b[z][x.d][c] = min(b[z][x.d][c],x.v+w[!x.d][c]);
        if(c==n[!x.d]) ans=min(ans,x.v);
    };
    auto qry=[&](int z,int d,ll x){
        int c=cnt(!d,x);
        ll res=INF;
        FOR(i,0,c+1) res = min(res,b[z][d][i]-i*x);
        return res+c*x-w[!d][c];
    };
    auto adv=[&](int j){
        add(0,a[j]), add(1,l[j]);
        l[j]=a[j];
        st &x=a[j];
        x.t+=T;
        if(x.v >= INF){x.t=INF; return;}
        int d = x.d^=1, o=x.q[d], &c=x.q[d];
        while(c < n[d] && t[d][c] <= x.t) c++;
        x.v = c==o ? INF : x.v+(c-o)*x.t-w[d][c]+w[d][o];
    };

    FOR(i,0,m){
        auto [x, d]=e[i];
        FOR(j,0,i) while(a[j].t <= x) adv(j);
        st &u=l[i], &v=a[i];
        u.t=x, u.d=d, u.v=qry(1,!d,x);
        u.q[d]=cnt(d,x), u.q[!d]=cnt(!d,x-T);
        add(0,u);
        v.t=x+T, v.d=!d, v.v=qry(0,d,x+T);
        v.q[d]=u.q[d], v.q[!d]=cnt(!d,x+T);
    }
    FOR(j,0,m) while(a[j].t < INF) adv(j);
    cout << ans << '\n';
}
