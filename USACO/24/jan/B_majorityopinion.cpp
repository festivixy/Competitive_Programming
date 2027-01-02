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
int a[N];
bool g[N];

void solve(){
    int n; cin >> n;
    fill_n(g, n+1, 0);
    FOR(i,0,n){
        cin >> a[i];
        g[a[i]] |= (i && a[i]==a[i-1]) || (i > 1 && a[i]==a[i-2]);
    }
    vi r;
    FOR(i,1,n+1) if(g[i]) r.pb(i);
    if(r.empty()) r.pb(-1);
    FOR(i,0,sz(r)) cout << r[i] << " \n"[i==sz(r)-1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;cin >> t;
    while(t--) solve();
}
