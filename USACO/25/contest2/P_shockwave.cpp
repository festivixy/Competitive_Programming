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
ll p[N];
int d[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n) cin >> p[i];

    auto ok=[&](ll k){
        ll lo=0, hi=k;
        FOR(i,0,n){
            int m=2*i-n+1;
            ll w=k*i-p[i];
            if(m < 0){
                if(w < 0) lo = max(lo,(w+m+1)/m);
            }else if(w < 0) return false;
            else if(m) hi = min(hi,w/m);
        }
        if(lo <= hi) return true;
        if(lo > min(hi+1,k)) return false;

        fill_n(d, n+1, 0);
        FOR(i,0,n){
            ll w=p[i]-hi*(n-1-i)-(k-1-hi)*i;
            if(w > 0) d[max(0ll,i-w+1)]++,d[min((ll)n,i+w)]--;
        }
        int cur=0;
        FOR(x,0,n) if(!(cur += d[x])) return true;
        return false;
    };
    ll l=(*max_element(p,p+n)+n-2)/(n-1), r=2*l;
    while(l < r){
        ll m=(l+r)/2;
        if(ok(m)) r=m;
        else l=m+1;
    }
    cout << l << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
