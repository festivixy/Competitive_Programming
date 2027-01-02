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
array<int,3> p[N];
int x[2][N],t[2][N],o[N],q[N],ans[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,0,n){
        auto &[l, r, k]=p[i];
        cin >> l >> r >> k;
        x[0][i]=l, x[1][i]=r;
        o[i]=q[i]=i;
    }
    FOR(z,0,2) sort(x[z], x[z]+n);
    sort(o, o+n, [&](int i,int j){return p[i][1]-p[i][0] > p[j][1]-p[j][0];});
    sort(q, q+n, [&](int i,int j){return p[i][2] > p[j][2];});

    auto get=[&](int z,int v){
        int res=0;
        for(int i = lower_bound(x[z], x[z]+n, v)-x[z]; i; i -= i&-i) res+=t[z][i];
        return res;
    };
    for(int i = 0, j = 0; i < n; i++){
        auto [l, r, k]=p[q[i]];
        for(; j < n && p[o[j]][1]-p[o[j]][0] >= k; j++) FOR(z,0,2)
            for(int e = lower_bound(x[z], x[z]+n, p[o[j]][z])-x[z]+1; e <= n; e += e&-e) t[z][e]++;
        ans[q[i]]=get(0,r-k+1)-get(1,l+k)-1;
    }
    FOR(i,0,n) cout << ans[i] << '\n';
}
