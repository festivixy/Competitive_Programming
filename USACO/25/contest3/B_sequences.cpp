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

const int N=105;
int a[N],d[N][N],h[N][N];

void solve(){
    int n, k; cin >> n >> k;
    FOR(i,0,n) cin >> a[i];

    FORR(l,0,n){
        h[l+1][n]=0;
        FOR(r,l,n){
            int m=r-l+1;
            h[l][r] = a[l]==a[r] ? h[l+1][r+1]+1 : 0;
            d[l][r]=m;
            FOR(p,1,m) d[l][r] = min(d[l][r],d[l][l+p-1]+(m%p==0 && h[l][l+p] >= m-p ? 0 : d[l+p][r]));
        }
    }
    cout << (d[0][n-1] <= k ? "YES\n" : "NO\n");
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
