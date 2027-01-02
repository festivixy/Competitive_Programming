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

void solve(){
    int m, k; cin >> m >> k;
    vi a;
    FOR(i,0,5) if(k>>i&1){
        a.pb((1<<(1<<i))-1);
        m -= a.back();
    }
    if(m > 0 && m&1){
        if(k&1) a[0]=2, m--;
        else a.pb(1),a.pb(2),m-=3;
    }
    if(m < 0){cout << "-1\n"; return;}
    a.pb(m/2),a.pb(m/2);
    cout << sz(a) << '\n';
    FOR(i,0,sz(a)) cout << a[i] << " \n"[i==sz(a)-1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
