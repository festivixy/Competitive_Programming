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

const int N=5005,M=1e6+5,P=1e9+7;
int p[N],x[N],ans[M];

void solve(){
    int n, m; ll k;cin >> n >> m >> k;
    FOR(i,0,n) cin >> p[i];
    FOR(i,0,n) cin >> x[i];
    fill(ans, ans+m, 0);

    int g = 2*k/m%n, w = 2*k%m;
    vi b(n), id(n);
    iota(all(id), 0);
    auto in=[&](int i, int j){
        int d = x[j]-x[i];
        return (d<0 ? d+m : d) < w;
    };

    FOR(z,0,2){
        auto dfs=[&](auto&&dfs,int l,int r,vi c,vi a)->void{
            vi v;
            each(j,c){
                bool t = in(l,j);
                if((j>=l && j<r) || t!=in(r-1,j)){
                    v.pb(j);
                    continue;
                }
                int h=(g+t)%n;
                if(!h) continue;
                unsigned long long y = p[j], q = (P+1-p[j])%P;
                FOR(i,0,h) b[i] = (y*a[i]+q*a[i-h+n])%P;
                FOR(i,h,n) b[i] = (y*a[i]+q*a[i-h])%P;
                swap(a,b);
            }
            if(r-l == 1){
                int i = (x[l]+k)%m;
                if(z) i=(m-i)%m;
                ans[i] = (ans[i]+(ll)p[l]*a[(n-l)%n])%P;
                return;
            }
            int h=(l+r)/2;
            dfs(dfs,l,h,v,a);
            dfs(dfs,h,r,v,a);
        };
        vi a(n); a[0]=1;
        dfs(dfs,0,n,id,a);

        reverse(p+1,p+n),reverse(x+1,x+n);
        FOR(i,0,n) p[i]=(P+1-p[i])%P,x[i]=(m-x[i])%m;
    }

    FOR(i,0,m) cout << ans[i] << (i<m-1 ? ' ' : '\n');
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}