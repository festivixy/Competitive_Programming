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

const int N=755;
int a[N][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, ans=0; cin >> n;
    FOR(j,1,n) FOR(i,0,j){
        cin >> a[i][j];
        ans += max(0,-a[i][j]);
    }

    FORR(l,0,n){
        int g=0, k=0;
        FOR(r,l+1,n){
            k += max(0,-a[l][r]);
            a[l][r] = g+max(0,a[l][r]);
            g=1e9;
            FOR(m,l+1,r+1) g = min(g,a[l][m]+a[r][m]);
            a[r][l]=g-k;
        }
    }
    cout << ans+a[n-1][0] << '\n';
}
