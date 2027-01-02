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

const int N=1e5+5,P=1e9+7;
ll m[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, d, a, b; cin >> n >> d >> a >> b;
    FOR(i,0,n) cin >> m[i];
    nth_element(m, m+a-1, m+n, greater<ll>());

    ll l=0, r=2e9+1, w=(a-b)*d;
    auto sum=[&](ll v){
        ll res=0;
        FOR(i,0,a) res += clamp(v-m[i],0ll,d);
        return res;
    };
    while(l < r){
        ll v=(l+r+1)/2;
        if(sum(v) <= w) l=v;
        else r=v-1;
    }
    w -= sum(l);

    ll ans=0;
    FOR(i,0,n){
        if(i < a){
            bool ok = m[i] <= l && l < m[i]+d && w;
            m[i] += clamp(l-m[i],0ll,d)+ok;
            w -= ok;
        }
        ans = (ans+m[i]%P*(m[i]%P))%P;
    }
    cout << ans << '\n';
}
