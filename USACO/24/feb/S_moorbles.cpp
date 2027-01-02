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

const int N=3e5+5;
int a[N][2],w[N];

void solve(){
    int n, m, k; cin >> n >> m >> k;
    FOR(i,0,m){
        int h[2]={}, l[2]={1000,1000};
        FOR(j,0,k){
            int x; cin >> x;
            h[x&1]=max(h[x&1],x), l[x&1]=min(l[x&1],x);
        }
        FOR(z,0,2) a[i][z] = h[!z] ? -h[!z] : l[z];
    }
    w[m]=1;
    FORR(i,0,m) w[i] = max(1,w[i+1]-max(a[i][0],a[i][1]));
    if(n < w[0]){cout << "-1\n"; return;}

    FOR(i,0,m){
        bool z=n+a[i][0] < w[i+1];
        n+=a[i][z];
        cout << (z ? "Odd" : "Even") << " \n"[i==m-1];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
