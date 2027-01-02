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

const int P=1e9+7;

ll pw(ll a,ll b){
    ll res=1;
    for(; b; b >>= 1, a = a*a%P) if(b&1) res=res*a%P;
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    map<ll,ll> h;
    h[0]=0;
    ll ans=0;
    auto add=[&](auto i,auto j,int z){
        if(j==h.end()) return;
        ll l=j->f-i->f, b=j->s-i->s, q=b/l, r=b%l;
        ans = (ans+z*(q ? pw(3,q-1)*(l+2*r)%P : r)+P)%P;
    };
    auto bad=[&](auto i,ll m,ll b,auto j){
        return (b-i->s)*(j->f-m) <= (j->s-b)*(m-i->f);
    };

    while(n--){
        ll m, b; cin >> m >> b;
        auto r=h.lower_bound(m), l=prev(r);
        if(r==h.end() ? b <= l->s : r->f==m ? b <= r->s : bad(l,m,b,r)){
            cout << ans << '\n';
            continue;
        }
        add(l,r,-1);
        auto x=r;
        if(r != h.end() && r->f==m) r=next(r), add(x,r,-1), h.erase(x);
        x=h.emplace_hint(r,m,b);
        while(r != h.end() && (r->s <= b || (next(r) != h.end() && bad(x,r->f,r->s,next(r))))){
            add(r,next(r),-1);
            r=h.erase(r);
        }
        while(l->f && bad(prev(l),l->f,l->s,x)){
            add(prev(l),l,-1);
            l=prev(h.erase(l));
        }
        add(l,x,1),add(x,r,1);
        cout << ans << '\n';
    }
}
