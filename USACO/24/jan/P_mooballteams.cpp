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

const int N=1<<18,P=1e9+7;
struct nd{ ll a,b,w,v; } t[2*N];
int q[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    fill_n(t, 2*N, nd{1,1,1,1});
    FOR(i,0,n){
        int x, y; cin >> x >> y;
        q[x]=y;
        t[N+y]={1,2,2,2};
    }

    auto pull=[&](int i){
        const nd &x=t[2*i], &y=t[2*i+1];
        t[i]={x.a*y.a%P, x.b*y.b%P, (x.a*(y.w-y.b+P)+x.w*y.b)%P, (x.b*(y.v-y.a+P)+x.v*y.a)%P};
    };
    FORR(i,1,N) pull(i);
    auto upd=[&](int i,nd x){
        t[i += N]=x;
        while(i >>= 1) pull(i);
        auto [a, b, w, v]=t[1];
        return (2*(a-1)*(b-1)-w-v+2*(a+b-1))%P;
    };
    ll ans=0;
    FOR(i,1,n+1){
        ans -= upd(q[i],{1,1,1,1});
        ans += upd(q[i],{2,1,2,2});
    }
    cout << (2*ans%P+P)%P << '\n';
}
