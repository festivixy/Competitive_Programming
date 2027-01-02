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
int c[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; ll m, ans=0; string a; cin >> n >> m >> a;
    FOR(i,0,n){
        cin >> c[i];
        ans+=c[i];
    }
    FOR(i,0,n) if(a[i]=='R' && a[(i+1)%n]=='L'){
        ll x=0, y=0;
        for(int j = (i+n-1)%n; a[j]=='R'; j = (j+n-1)%n) x+=c[j];
        for(int j = (i+2)%n; a[j]=='L'; j = (j+1)%n) y+=c[j];
        ans -= min(x,m)+min(y,m);
    }
    cout << ans << '\n';
}
