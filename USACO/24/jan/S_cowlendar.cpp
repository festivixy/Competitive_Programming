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

    int n; cin >> n;
    vll a(n), v;
    each(x, a) cin >> x;
    sort(all(a));
    a.erase(unique(all(a)),a.end());

    ll m=a[0]/4, ans=0;
    if(sz(a) < 4){
        cout << m*(m+1)/2 << '\n';
        return 0;
    }
    FOR(i,0,4) FOR(j,0,i){
        ll d=a[i]-a[j];
        for(ll x = 1; x*x <= d; x++) if(d%x==0) v.pb(x),v.pb(d/x);
    }
    sort(all(v));
    v.erase(unique(all(v)),v.end());

    each(x, v) if(x <= m){
        ll r[4];
        int k=0;
        each(y, a){
            r[k]=y%x;
            int i=0;
            while(r[i] != r[k]) i++;
            if(i==k && ++k > 3) break;
        }
        if(k < 4) ans+=x;
    }
    cout << ans << '\n';
}
