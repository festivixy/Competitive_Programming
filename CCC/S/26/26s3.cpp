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

const int N = 1e5+5;
int p[N];  ll c[4];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    int m = min(n, 4), tot=1;
    FOR(i,0,m) cin >> c[i], tot*=3;

    if(c[0] < 0){
        srand(time(0));
        iota(p, p+n, 1);
        FOR(i,0,400) swap(p[i], p[i+rand()%(n-i)]);
        cout << "100\n";
        for(int i = 0; i < 400; i+=4){
            cout << "2 2\n";
            cout << p[i]<<' '<<p[i+1] << '\n';
            cout << p[i+2]<<' '<<p[i+3] << '\n';
        }
        return 0;
    }

    FOR(x,1,tot){
        vi g[3];
        ll a[3]={};
        for(int i=0, y=x; i < m; i++, y/=3){
            a[y%3]+=c[i];
            g[y%3].pb(i+1);
        }
        if(!a[1] || !a[2] || gcd(a[1], a[2]) == 1) continue;

        cout << "YES\n" << sz(g[1]) << ' ' << sz(g[2]) << '\n';
        FOR(j,1,3) FOR(i, 0, sz(g[j])) cout << g[j][i] << " \n"[i+1 == sz(g[j])];
        return 0;
    }

    cout << "NO\n";
}