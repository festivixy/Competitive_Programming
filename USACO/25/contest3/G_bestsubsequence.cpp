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

const int N=4e5+5,P=1e9+7,B=1<<15;
int b[N],z[N];
ll h[N],p[B],q[B];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, t; cin >> n >> m >> t;
    p[0]=q[0]=1;
    FOR(i,1,B) p[i]=2*p[i-1]%P;
    FOR(i,1,B) q[i]=q[i-1]*p[B-1]%P*2%P;
    auto pw=[&](int e){
        return p[e%B]*q[e/B]%P;
    };

    m*=2;
    FOR(i,1,m+1){
        cin >> b[i];
        b[i] -= i&1;
    }
    sort(b+1, b+m+1);
    b[m+1]=n;
    FOR(i,0,m+1){
        int l=b[i+1]-b[i];
        z[i+1] = z[i]+(i&1 ? 0 : l);
        h[i+1] = (h[i]*pw(l)+(i&1 ? pw(l)-1 : 0))%P;
    }
    auto get=[&](int x){
        int i=upper_bound(b, b+m+1, x)-b-1, l=x-b[i];
        return pll(z[i]+(i&1 ? 0 : l), (h[i]*pw(l)+(i&1 ? pw(l)-1 : 0))%P);
    };

    while(t--){
        int l, r, k; cin >> l >> r >> k;
        int c=r-l+1-k, x=get(l-1).f+c;
        pll u=get(r);
        if(u.f < x){
            cout << (pw(k)+P-1)%P << '\n';
            continue;
        }
        int j=lower_bound(z, z+m+2, x)-z, i=max(l-1,b[j]-z[j]+x);
        cout << (pw(r-i)*(pw(i-l+1-c)-1-get(i).s+P)+u.s)%P << '\n';
    }
}
