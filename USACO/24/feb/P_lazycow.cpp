#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=2e5+5;
#ifdef LOCAL
#define dbg(x) cerr<<#x<<"="<<(x)<<'\n'
#else
#define dbg(x)
#endif

const int P=1e9+7;
map<int,ll> h;
ll tot;

ll pw(ll a,ll e){
    ll r=1;
    for(; e; e>>=1, a=a*a%P) if(e&1) r=r*a%P;
    return r;
}
// B=qL+r over L days: r days of q+1, L-r of q, f(a)=3^{a-1}
ll cost(ll L,ll B){
    if(B<0) return 0;
    ll q=B/L, r=B%L;
    return q ? pw(3,q-1)*(L+2*r)%P : r;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    //vector<pair<int,ll>> v;
    h[0]=0;
    auto cs=[&](auto a,auto c){
        return cost(c->first-a->first,c->second-a->second);
    };
    auto ok=[&](auto a,auto b,auto c){
        return (b->second-a->second)*(c->first-a->first) > (c->second-a->second)*(b->first-a->first);
    };
    auto del=[&](auto it){
        auto a=prev(it), c=next(it);
        tot-=cs(a,it);
        if(c!=h.end()) tot+=cs(a,c)-cs(it,c);
        tot%=P;
        h.erase(it);
    };
    auto add=[&](int m,ll b){
        auto it=h.emplace(m,b).first, a=prev(it), c=next(it);
        tot+=cs(a,it);
        if(c!=h.end()) tot+=cs(it,c)-cs(a,c);
        tot%=P;
        return it;
    };

    FOR(i,0,n){
        int m; ll b; cin >> m >> b;
        //v.insert(upper_bound(all(v),make_pair(m,b)),{m,b});
        //vector<pair<int,ll>> st={{0,0}};
        //for(auto [x,y]:v){
        //    if(y <= st.back().second) continue;
        //    while(sz(st)>1){
        //        auto [x1,y1]=st[sz(st)-2];
        //        auto [x2,y2]=st.back();
        //        if((y2-y1)*(x-x1) > (y-y1)*(x2-x1)) break;
        //        st.pop_back();
        //    }
        //    st.push_back({x,y});
        //}
        //ll tot=0;
        //FOR(j,1,sz(st)) tot=(tot+cost(st[j].first-st[j-1].first,st[j].second-st[j-1].second))%P;
        auto c=h.upper_bound(m), a=prev(c);
        if(c==h.end() ? b > a->second : (b-a->second)*(c->first-a->first) > (c->second-a->second)*(m-a->first)){
            if(a->first == m) del(a);
            auto it=add(m,b);
            while(prev(it)!=h.begin() && !ok(prev(prev(it)),prev(it),it)) del(prev(it));
            while(next(it)!=h.end()){
                auto c=next(it), d=next(c);
                if(c->second <= b || (d!=h.end() && !ok(it,c,d))) del(c);
                else break;
            }
        }
        cout << (tot+P)%P << '\n';
    }
}