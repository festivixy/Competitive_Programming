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

const int N=3005;
short h[N][N];
int q[N],c[N],ans[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; string a; cin >> n >> a;
    FORR(i,0,n) FORR(j,i+1,n) h[i][j] = a[i]==a[j] ? h[i+1][j+1]+1 : 0;

    FOR(l,1,n+1){
        int m=0, k=n-l+1, z=0;
        auto les=[&](int i,int j){
            int x=h[i][j];
            return x < l && a[j+x] < a[i+x];
        };
        FOR(i,0,k+1){
            while(m && (i==k || les(q[m-1],i))) m--, c[i-(m ? q[m-1] : -1)-1]++;
            q[m++]=i;
        }
        FORR(i,1,k+1) ans[z+=c[i]]++, c[i]=0;
    }
    FOR(i,1,n+1) cout << ans[i] << '\n';
}
