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
bool a[2][N],o[2][N];
string w[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    FOR(i,1,n+1) cin >> w[i];
    FOR(z,0,2){
        bool x=1, y=0;
        FOR(k,1,n+1){
            int i = z ? n+1-k : k;
            a[z][i]=x, o[z][i]=y;
            if(k&1) x &= w[i]=="true";
            else if(w[i]=="or") y|=x, x=1;
        }
    }
    while(q--){
        int l, r; string t; cin >> l >> r >> t;
        bool x=o[0][l]||o[1][r], y=a[0][l]&&a[1][r];
        cout << ((t=="true" ? x || y : !x) ? 'Y' : 'N');
    }
    cout << '\n';
}
