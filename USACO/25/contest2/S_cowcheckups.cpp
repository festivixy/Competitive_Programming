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

const int N=5e5+5;
int a[N],b[N],c[N],d[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,1,n+1) cin >> a[i];
    FOR(i,1,n+1) cin >> b[i];

    ll ans=0;
    FORR(t,1,(n+1)/2+1) for(int i = t; i; i = i==t && 2*t <= n ? n+1-t : 0){
        c[a[i]]++;
        ans += (ll)t*(c[b[i]]+d[a[i]]);
        d[b[i]]++;
        if(a[i]==b[i]) ans += (i*(i-1ll)+(n-i)*(n-i+1ll))/2;
    }
    cout << ans << '\n';
}
