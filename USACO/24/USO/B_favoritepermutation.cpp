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
int h[N],p[N];
bool g[N];

void solve(){
    int n; cin >> n;
    fill_n(g, n+1, 0);
    bool ok=true;
    FOR(i,0,n-1){
        cin >> h[i];
        if(i < n-2) ok &= !g[h[i]], g[h[i]]=1;
    }
    if(!ok || h[n-2] != 1){cout << "-1\n"; return;}

    int l=0, r=n-1;
    FORR(i,1,n+1) if(!g[i]) p[r]=i, swap(l,r);
    FOR(i,0,n-2){
        if(p[l] > p[r]) p[++l]=h[i];
        else p[--r]=h[i];
    }
    FOR(i,0,n) cout << p[i] << " \n"[i==n-1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
