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

const int N = 5e5+5;
int a[N],b[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    int t = n*m, p=max(t-1, 1);
    ll h = 1;
    FOR(i,0,t) cin >> a[i];

    auto go=[&](){
        // FOR(i,0,n) FOR(j,0,m) b[j*n+i]=a[i*m+j];
        // copy(b, b+t, a);
        h = h*n%p;
        swap(n, m);
    };

    int q, c=0;cin >> q;
    while(q--){
        int o; cin >> o;
        if(o == 1){
            c^=1;
            continue;
        }
        if(c) go();
        c = 0;
        cin >> n;
        m=t/n;
    }
    if(c){
        go();
    }
    FOR(i,0,t) b[i == t-1 ? i : i*h%p]=a[i];

    cout << n << ' ' << m << '\n';
    FOR(i,0,t) cout << b[i] << " \n"[(i+1)%m == 0];
}