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

const int N=505,P=1e9+7;
int a[N],b[N],p[N],o[N][N],d[N][N],g[N][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,1,n+1) cin >> a[i], a[i]+=a[i-1];
    FOR(i,1,n+1) cin >> b[i], b[i]+=b[i-1];

    auto srt=[&](int *o,int *a,int i){
        iota(o, o+i, 0);
        sort(o, o+i, [&](int x,int y){
            return ll(a[i]-a[x])*(i-y) < ll(a[i]-a[y])*(i-x);
        });
    };
    FOR(i,1,n+1) srt(o[i],b,i);

    d[0][0]=1;
    FOR(i,1,n+1){
        srt(p,a,i);
        FOR(y,0,n) FOR(k,0,i) g[y][k+1]=(g[y][k]+d[p[k]][y])%P;
        FOR(j,1,n+1){
            int k=0;
            ll z=0;
            FOR(q,0,j){
                int y=o[j][q];
                while(k < i && ll(a[i]-a[p[k]])*(j-y) <= ll(b[j]-b[y])*(i-p[k])) k++;
                z+=g[y][k];
            }
            d[i][j]=z%P;
        }
    }
    cout << d[n][n] << '\n';
}
