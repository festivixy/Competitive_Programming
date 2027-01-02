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

const int N=5e5+5;
int w[N],l[2*N],p[2];
ll t[2*N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,0,n) cin >> w[i];

    p[0]=p[1]=N, l[N]=1e6, t[N]=w[0];
    ll a=l[N], cur=a*w[0], b=0, ans=0;
    int z=1, e=1;
    FOR(i,1,n){
        int c; cin >> c;
        while(a > c){
            int j=p[e];
            ll x=min((ll)l[j],a-c);
            a -= x,cur -= x*(z*t[j]+b);
            if(!(l[j] -= x)) p[e] -= 2*e-1;
        }
        if(a < c){
            int j = p[e] += 2*e-1;
            l[j]=c-a, t[j]=-z*b;
            a=c;
        }
        ans += cur;

        cur = a*w[i]-cur;
        z=-z, b=w[i]-b, e^=1;
        while(p[0] <= p[1] && z*t[p[e]]+b <= 0){
            int j=p[e];
            a -= l[j],cur -= l[j]*(z*t[j]+b);
            p[e] -= 2*e-1;
        }
        cout << ans+cur << '\n';
    }
}
