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
int h[N],a[N],o[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n) cin >> h[i];
    FOR(i,0,n) cin >> a[i];
    FOR(i,0,n){
        int t; cin >> t;
        o[t]=i;
    }

    int lo=0, hi=2e9;
    FOR(i,1,n){
        int x=h[o[i-1]]-h[o[i]], y=a[o[i-1]]-a[o[i]];
        if(y > 0) lo = max(lo, x > 0 ? 0 : -x/y+1);
        else if(x <= 0) hi=-1;
        else if(y) hi = min(hi,(x-1)/-y);
    }
    cout << (lo <= hi ? lo : -1) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
