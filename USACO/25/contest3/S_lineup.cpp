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
int a[N],m[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n) cin >> a[i];
    m[n]=0;
    FORR(i,0,n) m[i]=max(a[i],m[i+1]);

    vi res;
    bool ok=true;
    for(int i = 0, l = 0, g = 0; i < n; i++){
        if(a[i] < m[i]){
            g = max(g,a[i]);
            continue;
        }
        res.pb(a[i]);
        if(ok && g && g >= m[i+1]){
            ok=false;
            a[i]=-1;
            FORR(j,l,i+1) m[j]=max(a[j],m[j+1]);
            i=l-1;
        }else l=i+1;
        g=0;
    }
    FOR(i,0,sz(res)) cout << res[i] << " \n"[i==sz(res)-1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
