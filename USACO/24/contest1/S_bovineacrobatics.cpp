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

const int N=2e5+5;
pii p[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k; cin >> n >> m >> k;
    FOR(i,0,n) cin >> p[i].f >> p[i].s;
    sort(p, p+n);

    ll ans=0;
    for(int i = 0, j = 0; i < n; i++){
        for(; p[i].f-p[j].f >= k; j++) m += p[j].s;
        p[i].s = min(p[i].s,m);
        m-=p[i].s, ans+=p[i].s;
    }
    cout << ans << '\n';
}
