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

const int N=5e6+5,P=1e9+7;
int h[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    h[1]=1;
    FOR(i,2,n+1) h[i] = (ll)(P-P/i)*h[P%i]%P;
    FOR(i,1,n+1) h[i] = (ll)h[i]*h[i]%P*((P+1)/2)%P;

    auto cal=[&](int k,int d){
        if(d < 0) return 0ll;
        ll res=1, t=1;
        FOR(j,1,min(k,d)+1){
            t = t*(k-j+1)%P*(d-j+1)%P*h[j]%P;
            res += t;
        }
        return res%P;
    };

    int c, u; cin >> c >> u;
    ll x=1, y=0;
    FOR(i,1,q){
        int e, v; cin >> e >> v;
        int k=e-c-1;
        ll l=cal(k,v-u-1), m=cal(k,v-u), r=cal(k,v-u+1);
        tie(x,y)=pll((x*m+y*l)%P, (x*(r-m+P)+y*(m-l+P))%P);
        c=e,u=v;
    }
    ll ans=(x+y)%P;
    FOR(i,0,n-q) ans=ans*2%P;
    cout << ans << '\n';
}
