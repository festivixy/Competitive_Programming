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

const int N=1e5+5;
pll a[11][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n;
    FOR(i,1,n){
        ll p, d, e; cin >> p >> d >> e;
        FOR(c,0,11){
            pll u=a[c][p-1];
            a[c][i]={max(d,u.f),u.s+e};
            d=min(d,u.f);
        }
    }
    FOR(c,0,11){
        sort(a[c], a[c]+n);
        FOR(i,1,n) a[c][i].s=max(a[c][i].s,a[c][i-1].s);
    }

    cin >> m;
    while(m--){
        int x, c; cin >> x >> c;
        cout << prev(upper_bound(a[c], a[c]+n, pll(x,2e18)))->s << '\n';
    }
}
