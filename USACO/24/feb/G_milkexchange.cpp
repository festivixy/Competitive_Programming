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
int a[N],y[N],q[2*N];
ll d[2*N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m=0; cin >> n;
    FOR(i,0,n){
        cin >> a[i];
        y[i]=n;
    }
    FOR(i,0,2*n){
        int k=a[i%n];
        while(m && a[q[m-1]%n] > k){
            int j=q[--m];
            if(j < n) y[j]=min(n,i-j);
        }
        if(i >= n){
            int x=i-q[m-1], z=y[i-n];
            d[0]+=k, d[x]-=k, d[z]-=k, d[x+z]+=k;
        }
        q[m++]=i;
    }

    ll ans=0, c=0;
    FOR(i,1,n+1){
        ans += c += d[i-1];
        if(i > 1) cout << ans << '\n';
    }
    cout << ans << '\n';
}
