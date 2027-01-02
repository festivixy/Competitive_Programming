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
int d[N][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p, a, b, m=0; cin >> n >> p >> a >> b;
    int x=a, y=b;
    while(p--){
        int u=a, v=b;
        if(p) cin >> u >> v;
        while(x != u || y != v){
            d[x][y]=m++;
            x += (u > x)-(u < x);
            y += (v > y)-(v < y);
        }
    }
    while(n--){
        cin >> x >> y >> a >> b;
        int k=abs(d[x][y]-d[a][b]);
        cout << min(k,m-k) << '\n';
    }
}
