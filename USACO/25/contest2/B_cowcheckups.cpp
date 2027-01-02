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

const int N=7505;
int a[N],b[N],cnt[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, tot=0; cin >> n;
    FOR(i,0,n) cin >> a[i];
    FOR(i,0,n){
        cin >> b[i];
        tot += a[i]==b[i];
    }

    FOR(c,0,2*n-1){
        int cur=tot;
        for(int l = c/2, r = c-l; l >= 0 && r < n; l--, r++){
            cur += (a[l]==b[r])+(a[r]==b[l])-(a[l]==b[l])-(a[r]==b[r]);
            cnt[cur]++;
        }
    }
    FOR(i,0,n+1) cout << cnt[i] << '\n';
}
