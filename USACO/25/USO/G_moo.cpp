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

const int N=1e6+5,P=1e9+7;
ll h[N];

ll pw(ll a,ll b){
    ll res=1;
    for(; b; b >>= 1, a = a*a%P) if(b&1) res=res*a%P;
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll k, n, l; string a; cin >> k >> n >> l >> a;
    h[0]=1;
    FOR(i,1,n+1) h[i]=h[i-1]*i%P;

    ll p=1, q=1;
    int c=0;
    FORR(i,0,n){
        if(a[i]=='O'){
            c++;
            continue;
        }
        p = p*h[c]%P;
        c -= k;
        q = q*h[c]%P*h[k]%P;
    }
    cout << pw(p*pw(q,P-2)%P,l) << '\n';
}
