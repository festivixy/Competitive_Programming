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

const int N=2005;
bool g[N][N];
int cnt[N/2][N/2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, ans=0; cin >> n >> q;
    auto upd=[&](int i,int j){
        int &c=cnt[min(i,n+1-i)][min(j,n+1-j)];
        ans -= min(c,4-c);
        c += (g[i][j]^=1) ? 1 : -1;
        ans += min(c,4-c);
    };
    FOR(i,1,n+1) FOR(j,1,n+1){
        char c; cin >> c;
        if(c=='#') upd(i,j);
    }

    cout << ans << '\n';
    while(q--){
        int i, j; cin >> i >> j;
        upd(i,j);
        cout << ans << '\n';
    }
}
