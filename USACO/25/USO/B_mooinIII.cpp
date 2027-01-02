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
int p[N][26],q[N][26],d[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; string a; cin >> n >> m >> a;
    a = " "+a+"#";
    FOR(c,0,26) q[n+1][c]=n+1;
    FOR(i,1,n+1) FOR(c,0,26) p[i][c] = a[i]-'a'==c ? i : p[i-1][c];
    FORR(i,1,n+1){
        FOR(c,0,26) q[i][c] = a[i]-'a'==c ? i : q[i+1][c];
        d[i] = a[i]==a[i+1] ? d[i+1] : i+1;
    }

    while(m--){
        int l, r; cin >> l >> r;
        ll ans=-1;
        FOR(c,0,26){
            int k=p[r][c], i = a[l]-'a'==c ? d[l] : l;
            if(i >= k) continue;
            for(int j : {p[(i+k)/2][c], q[(i+k)/2][c]}) if(i < j && j < k) ans=max(ans,ll(j-i)*(k-j));
        }
        cout << ans << '\n';
    }
}
