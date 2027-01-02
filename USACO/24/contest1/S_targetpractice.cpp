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

const int N=2e5+15;
bool g[N];
int c[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    while(n--){
        int x; cin >> x;
        g[x+m+3]=1;
    }
    string a; cin >> a;

    int ans=0;
    FOR(d,-2,3){
        int cur=0, x=m+3;
        fill_n(c, N, 0);
        each(z, a){
            if(z=='F') cur += g[x] && !c[x]++;
            x += (z=='R')-(z=='L');
        }
        FORR(i,0,m){
            int v=(a[i]=='R')-(a[i]=='L');
            x-=v;
            if(!v) cur -= g[x] && !--c[x];
            if(abs(v+d) < 2) ans = max(ans, cur+(v==-d && g[x] && !c[x]));
            if(!v) cur += g[x+d] && !c[x+d]++;
        }
    }
    cout << ans << '\n';
}
