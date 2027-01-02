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
int a[N][N],c[2*N];
pii p[2*N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,0,n) FOR(j,0,n){
        cin >> a[i][j];
        c[a[i][j]]++;
        p[a[i][j]]={i,j};
    }

    int x=0, y=0;
    FOR(v,2,2*n+1) if(c[v]==1) x=p[v].f,y=p[v].s;
    auto val=[&](int i,int j){
        return c[a[i][y]]+c[a[x][j]];
    };
    bool z = val(0,0) > n+1 || (val(0,0)==n+1 && val(0,1) > n+1);
    FOR(i,0,n) FOR(j,0,n) cout << (z ? 2*n+2-val(i,j) : val(i,j)) << " \n"[j==n-1];
}
