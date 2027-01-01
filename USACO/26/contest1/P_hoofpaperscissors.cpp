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
array<int,3> a[N];

void solve(){
    int n, m=0;cin >> n;
    ll l = 0;
    FOR(i,0,n){
        int x, y, z; cin >> x >> y >> z;
        x-=z; y-=z;
        if(!x && !y) continue;
        int up = y>0 || (!y && x>0);
        if(!up) x=-x,y=-y;
        a[m++]={x,y,up};
        l += up;
    }

    sort(a, a+m, [](const auto& u, const auto& v){
        return (ll)u[0]*v[1] > (ll)u[1]*v[0];
    });
    auto c3=[](ll x){
        return x*(x-1)*(x-2)/6;
    };

    ll ans = c3(m);
    for(int i=0,j=0; i < m; i=j){
        ll c=0, d=0;
        while(j < m && (ll)a[i][0]*a[j][1] == (ll)a[i][1]*a[j][0]){
            if(a[j++][2]) c++;
            else d++;
        }
        ans -= c3(l)-c3(l-c) + c3(m-l)-c3(m-l-d) + c*d*(2*m-c-d-2)/2;
        l += d-c;
    }
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}