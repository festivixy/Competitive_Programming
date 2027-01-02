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
int a[N],c[N],l[N],r[N];
set<int> g[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q; cin >> n >> q;
    FOR(i,1,n+1){
        cin >> a[i];
        c[a[i]]++;
    }

    vi v;
    auto upd=[&](int x,int d){
        int k=c[x];
        if(k && d){
            g[k].erase(x);
            if(sz(g[k])) l[k]=*g[k].begin(), r[k]=*g[k].rbegin();
            else v.erase(lower_bound(all(v),k));
        }
        k = c[x] += d;
        if(!k) return;
        if(g[k].empty()) v.insert(lower_bound(all(v),k), k);
        g[k].insert(x);
        l[k]=*g[k].begin(), r[k]=*g[k].rbegin();
    };
    FOR(x,1,n+1) upd(x,0);

    while(q--){
        int i, x; cin >> i >> x;
        upd(a[i],-1),upd(a[i]=x,1);

        int ans=0, lo=n, hi=0, j=sz(v), m=v.back();
        each(k, v){
            while(j && v[j-1]+k >= m){
                j--;
                lo=min(lo,l[v[j]]), hi=max(hi,r[v[j]]);
            }
            ans = max({ans,hi-l[k],r[k]-lo});
        }
        cout << ans << '\n';
    }
}
