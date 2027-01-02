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
ll h[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    FOR(i,0,n) cin >> h[i];
    while(m--){
        ll c, b=0;cin >> c;
        for(int i = 0; i < n && b < c; i++) if(h[i] > b){
            ll t=min(h[i],c);
            h[i] += t-b;
            b=t;
        }
    }
    FOR(i,0,n) cout << h[i] << '\n';
}
