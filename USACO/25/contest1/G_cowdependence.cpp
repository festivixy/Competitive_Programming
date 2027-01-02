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
int d[N];
vi p[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,0,n){
        int x; cin >> x;
        p[x].pb(i);
    }

    FOR(v,1,n+1) if(sz(p[v])){
        int *a=p[v].data(), m=sz(p[v]);
        for(int x = 1, y; x <= n; x = y){
            int i=0, j, cnt=1;
            y = n+1;
            while((j = upper_bound(a+i, a+min(m,i+x+1), a[i]+x)-a) < m){
                y = min(y,a[j]-a[i]);
                cnt++;
                i=j;
            }
            d[x] += cnt,d[y] -= cnt;
        }
    }

    FOR(i,1,n+1){
        d[i] += d[i-1];
        cout << d[i] << '\n';
    }
}
