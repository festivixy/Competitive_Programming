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

const int N=1e4+5,P=1e9+7;
ll w[N];

ll pw(ll a,int b){
    ll res=1;
    for(; b; b >>= 1, a = a*a%P) if(b&1) res=res*a%P;
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, m; cin >> n >> q >> m;
    map<int,int> t;
    while(q--){
        int a, h; cin >> a >> h;
        int &x=t[h];
        x = x ? min(x,a) : a;
    }

    fill_n(w, m+1, 1);
    int p=0;
    for(auto [h, a] : t){
        ll o=0, x=0, y=0;
        FOR(c,1,m+1){
            ll z=w[c]*pw(c,a-p)%P;
            y=(y+x)%P;
            x=(x+(z-o+P)*pw(c,h-1-a))%P;
            w[c]=y, o=z;
        }
        p=h;
    }
    cout << w[m]*pw(m,n-p)%P << '\n';
}
