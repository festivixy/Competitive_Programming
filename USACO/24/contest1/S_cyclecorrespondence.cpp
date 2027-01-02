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

const int N=5e5+5;
int p[N],c[2][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, x; cin >> n >> k;
    FOR(i,1,k+1){
        cin >> x;
        p[x]=i;
    }
    int u=n-k, ans=0;
    FOR(i,0,k){
        cin >> x;
        if(!p[x]) u--;
        else ans = max({ans, ++c[0][(p[x]+k-i)%k], ++c[1][(p[x]+i)%k]});
    }
    cout << u+ans << '\n';
}
