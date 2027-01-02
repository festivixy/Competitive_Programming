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
ll p[N],w[N],ans[N];
int l[N],r[N];

void solve(){
    int n; cin >> n;
    FOR(i,1,n+1) cin >> p[i];
    FOR(i,1,n+1) cin >> w[i], ans[i]=0;

    using ar = array<ll,3>;
    priority_queue<ar,vector<ar>,greater<ar>> q;
    auto add=[&](int i,int j){
        r[i]=j,l[j]=i;
        if(!i || j > n) return;
        ll v=w[i]+w[j];
        q.push({(p[j]-p[i]+v-1)/v*2-i%2,i,j});
    };
    FOR(i,0,n+1) add(i,i+1);
    while(!q.empty()){
        auto [t, i, j]=q.top();
        q.pop();
        if(ans[i] || ans[j]) continue;
        ans[i]=ans[j]=t;
        add(l[i],r[j]);
    }
    FOR(i,1,n+1) cout << ans[i] << " \n"[i==n];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
