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

int cnt[27][26];
bool ok[27][26];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k; cin >> n >> k;
    string a;cin >> a;
    a = "{{"+a+"{|";

    auto upd=[&](int i,int d){
        FOR(j, i-2, i+1) if(a[j] != a[j+1] && a[j+1] == a[j+2]){
            int x=a[j]-'a', y=a[j+1]-'a';
            cnt[x][y] += d;
            ok[x][y] |= cnt[x][y] >= k;
        }
    };
    for(int i = 2; i < n+2; i += 3) upd(i,1);

    FOR(i,2,n+2){
        char c = a[i];
        upd(i,-1);
        FOR(x,0,26){
            a[i]='a'+x;
            upd(i,1),upd(i,-1);
        }
        a[i]=c;
        upd(i,1);
    }

    vs ans;
    FOR(x,0,26) FOR(y,0,26) if(ok[x][y]) ans.pb({char('a'+x), char('a'+y), char('a'+y)});
    cout << sz(ans) << '\n';
    each(x, ans) cout << x << '\n';
}
