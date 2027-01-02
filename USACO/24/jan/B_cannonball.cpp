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
int q[N],v[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x; cin >> n >> x;
    FOR(i,1,n+1) cin >> q[i] >> v[i];

    int ans=0, k=1, d=1;
    for(int t = 0; t < 4e6 && x > 0 && x <= n; t++){
        if(!q[x]) k+=v[x], d=-d;
        else if(q[x]==1 && v[x] <= k) ans++, q[x]=2;
        x += k*d;
    }
    cout << ans << '\n';
}
