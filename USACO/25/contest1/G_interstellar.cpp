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

const int N=5e5+5,P=1e9+7;
int dp[N],del[2*N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; string a; cin >> n >> a;
    a = " "+a;

    int lr=0, lb=0, lo=0, mx=0;
    ll w[2]={};
    dp[0]=1;
    FOR(i,1,n+1){
        if(a[i]=='R'){
            FOR(j,i,mx+1) del[j]=0;
            w[0]=w[1]=mx=0;
            lr=i, lo=lb;
            continue;
        }
        ll &x = w[i&1];
        x += P-del[i];
        if(2*lr-i >= lo) x += dp[2*lr-i];
        if(i-2 >= lr) x += dp[i-2];
        x %= P;
        dp[i] = (x+(a[i]=='X' ? dp[i-1] : 0))%P;

        if(a[i]=='B'){
            FOR(j,lb,i) del[2*i-j] = (del[2*i-j]+dp[j])%P;
            mx = max(mx,2*i-lb);
            lb=i;
        }
    }
    cout << dp[n] << '\n';
}
