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

const int N=1005;
int a[2*N],nx[N],x[N],ans[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, c; cin >> n >> c;
    vi v;
    FOR(i,0,n){
        cin >> a[i]; a[i+n]=a[i]+c;
        FOR(j,0,i) v.pb(min(a[i]-a[j], c-a[i]+a[j]));
    }
    sort(all(v));
    v.erase(unique(all(v)), v.end());

    auto ok=[&](int k, int d){
        for(int i=0,j=0; i < n; i++){
            while(a[j]-a[i] < d) j++;
            nx[i]=j;
        }
        FOR(i, 0, 2*k+1) x[i] = i-1;
        FOR(z,0,n){
            bool ch = 0;
            FOR(i, 1, 2*k+1){
                int y = max(x[i-1]+1, i<=k ? nx[x[i+k]]-n : nx[x[i-k]]);
                if(y <= x[i]) continue;
                if(y > n-2*k+i-1) return 0;
                x[i]=y;
                ch = 1;
            }
            if(!ch) return 1;
        }
        return 0;
    };

    auto dfs=[&](auto&&dfs,int l,int r,int lo,int hi)->void{
        if(l > r) return;
        int m=(l+r)/2, p=lo, q=hi;
        while(p < q){
            int g=(p+q+1)/2;
            if(ok(m,v[g])) p=g;
            else q=g-1;
        }
        ans[m]=v[p];
        dfs(dfs,l,m-1,p,hi);
        dfs(dfs,m+1,r,lo,p);
    };
    dfs(dfs,1,n/2,0,sz(v)-1);

    FOR(i, 1, n/2+1) cout << ans[i] << (i<n/2 ? ' ' : '\n');
}