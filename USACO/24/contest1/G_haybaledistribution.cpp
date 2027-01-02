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
ll x[N],p[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, q; cin >> n;
    FOR(i,1,n+1) cin >> x[i];
    sort(x+1, x+n+1);
    FOR(i,1,n+1) p[i]=p[i-1]+x[i];

    cin >> q;
    while(q--){
        ll a, b; cin >> a >> b;
        ll k=(n*b+a+b-1)/(a+b);
        cout << x[k]*(k*a-(n-k)*b)-a*p[k]+b*(p[n]-p[k]) << '\n';
    }
}
