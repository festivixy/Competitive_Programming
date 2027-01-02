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
int a[N],b[N],hd[N],nx[N],c[N],r[N];

void solve(){
    int n, k; cin >> n >> k;
    FOR(i,1,n+1){
        cin >> a[i];
        b[i]=n,hd[i]=0;
    }
    sort(a+1, a+n+1);

    FOR(i,1,k+1){
        int x, y, t; cin >> x >> y >> t;
        int l = lower_bound(a+1, a+n+1, x)-a;
        r[i] = upper_bound(a+1, a+n+1, y)-a-1;
        c[i] = r[i]-l+1-t;
        nx[i]=hd[l], hd[l]=i;
    }

    int cur = 0;
    FOR(i,1,n+1){
        for(int e = hd[i]; e; e = nx[e])
            for(int j = r[e]; j; j -= j&-j) b[j] = min(b[j],cur+c[e]);
        cur++;
        for(int j = i; j <= n; j += j&-j) cur = min(cur,b[j]);
    }
    cout << cur << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
