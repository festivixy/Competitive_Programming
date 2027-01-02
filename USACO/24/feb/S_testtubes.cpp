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

void solve(){
    int n, p; cin >> n >> p;
    int c[2]={}, t[2], z=0;
    FOR(i,0,2){
        string a; cin >> a;
        FOR(j,0,n) c[i] += !j || a[j] != a[j-1];
        t[i]=a[n-1]-'0';
    }

    vii ans;
    auto pop=[&](int i,int j){
        ans.pb({i+1,j+1});
        c[i]--, t[i]^=3;
    };
    while(c[0] != 1 || c[1] != 1 || t[0]==t[1]){
        int i=c[1] > c[0];
        if(!c[!i]){
            if(c[i]==1) break;
            t[!i]=t[i], c[!i]=1;
            pop(i,!i);
        }else if(t[0]==t[1]) pop(i,!i);
        else{
            if(z) i = t[1]==z;
            z=t[i];
            pop(i,2);
        }
    }
    if(z) ans.pb({3, c[0] && (!c[1] || t[1]==z) ? 2 : 1});

    cout << sz(ans) << '\n';
    if(p > 1) for(auto [i, j] : ans) cout << i << ' ' << j << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
