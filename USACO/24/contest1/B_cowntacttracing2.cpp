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

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; string a; cin >> n >> a;
    vi v;
    int t=n, ans=0;
    for(int i = 0, j; i < n; i = j+1){
        for(j = i; j < n && a[j]=='1'; j++);
        if(i==j) continue;
        v.pb(j-i);
        t = min(t, i && j < n ? (j-i-1)/2 : j-i-1);
    }
    each(x, v) ans += (x+2*t)/(2*t+1);
    cout << ans << '\n';
}
