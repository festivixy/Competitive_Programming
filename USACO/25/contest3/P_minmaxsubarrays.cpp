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

const int N=1e6+5;
int a[N],l[N],r[N],hd[N],nx[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    FOR(i,1,n+1) cin >> a[i];
    FORR(i,1,n+1) nx[i]=hd[a[i]], hd[a[i]]=i;
    FOR(i,0,n+2) l[i]=max(0,i-1), r[i]=min(n+1,i+1);

    ll ans=0;
    FOR(v,1,n+1) for(int i = hd[v]; i; i = nx[i]){
        int x=l[i], y=r[i];
        ll c=((ll)(i-x)*(y-i)+1)/2;
        c += ((ll)(x-l[x])*(y-i)+(i-x)%2)/2;
        c += ((ll)(i-x)*(r[y]-y)+(y-i)%2)/2;
        ans += c*v;
        r[x]=y,l[y]=x;
    }

    FOR(i,1,n-1) ans -= max(0,a[i+1]-max(a[i],a[i+2]));
    for(int k : {4,6}) FOR(i,1,n-k+2){
        int x=0, y=0, z=0;
        FOR(j,0,k){
            int c=a[i+j]*8+j;
            if(c > x) z=y,y=x,x=c;
            else if(c > y) z=y,y=c;
            else if(c > z) z=c;
        }
        int m=1<<x%8|1<<y%8;
        if(m==10 || (k==4 ? m==5 || m==6 : m==18 || m==20)) ans -= y/8-z/8;
    }
    cout << ans << '\n';
}
