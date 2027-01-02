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
int c[N],e[N];
bool h[N];

void solve(){
    int n, q, m; cin >> n >> q >> m;
    FOR(i,1,n+1){
        cin >> c[i];
        e[i]=h[i]=0;
    }
    while(q--){
        int a, b; cin >> a >> b;
        e[a]=b, h[b]=1;
    }

    int x=0, z=0, r=0;
    bool ok=true;
    FOR(i,1,n+1){
        r = max(r,e[i-1]);
        if(h[i]){
            if(!c[i]) c[i]=x+1, z=i;
            else z=0;
            ok &= r <= i && c[i] > x;
        }else if(i < r){
            if(!c[i]) c[i]=1;
            if(c[i] > x) ok &= z > 0, c[z]=c[i];
        }else if(!c[i]) c[i]=1, z=i;
        x = max(x,c[i]);
    }
    if(!ok || x > m){cout << "-1\n"; return;}
    FOR(i,1,n+1) cout << c[i] << " \n"[i==n];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
