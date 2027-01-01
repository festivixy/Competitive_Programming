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

const int N=305;  const ll INF=1e18;
array<int,3> a[N];
int b[N];
ll d[N][N],cur[N],p[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, t, k; cin >> n >> m >> t >> k;
    FOR(i,1,n+1){
        cin >> a[i][1] >> a[i][0] >> a[i][2];
        b[i]=a[i][1];
    }
    FOR(i,1,m+1) cin >> p[i];
    sort(p+1, p+m+1, greater<ll>());
    FOR(i,1,m+1) p[i] += p[i-1];

    sort(b+1, b+n+1);
    FOR(j,0,n+1) fill(d[j],d[j]+m+1,-INF);
    d[0][0]=0;

    FOR(i,1,n+1){
        fill(cur,cur+m+1,-INF);
        FOR(j,0,n+1) if(a[j][0] < b[i]){
            int g=(b[i]-a[j][0]-1)/k;
            FOR(c,0,m+1){
                int x = min(m,c+g);
                cur[x] = max(cur[x],d[j][c]);
            }
        }
        FOR(j,1,n+1) if(a[j][0] >= b[i]){
            FOR(c,0,m+1){
                ll sum = 0;
                FOR(x,1,n+1) if(a[x][1] >= b[i] && a[x][0] <= a[j][0]) sum += a[x][2];
                d[j][c] = max(d[j][c], cur[c]+sum);
            }
        }
    }

    ll ans = 0;
    FOR(j,0,n+1){
        int g=(t-a[j][0])/k;
        FOR(c,0,m+1) ans = max(ans, d[j][c]+p[min(m,c+g)]);
    }


    cout << ans << '\n';
}