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

const int N=1005;
char g[N][N];

void solve(){
    int n, a, b; cin >> n >> a >> b;
    FOR(i,0,n) cin >> g[i];

    int ans=0;
    bool bad=false;
    FOR(i,0,n) FOR(j,0,n){
        char c=g[i][j], p = i>=b && j>=a ? g[i-b][j-a] : 'W';
        bad |= c=='B' && (p|32)=='w';
        if(c=='B' || (i+b < n && j+a < n && g[i+b][j+a]=='B') || (c=='G' && p < 'a')){
            ans++;
            g[i][j] |= 32;
        }
    }
    cout << (bad ? -1 : ans) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
