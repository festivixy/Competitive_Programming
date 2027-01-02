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
short a[3][N][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, ans=0;cin >> n >> q;
    while(q--){
        int x, y, z; cin >> x >> y >> z;
        ans += (++a[0][x][y] == n)+(++a[1][y][z] == n)+(++a[2][z][x] == n);
        cout << ans << '\n';
    }
}
