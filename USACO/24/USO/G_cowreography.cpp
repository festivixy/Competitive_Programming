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
int c[N],q[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k; string a, b; cin >> n >> k >> a >> b;
    int h=0, t=0, w=0;
    ll ans=0;
    FOR(i,0,n){
        int d=a[i]-b[i], r=i%k;
        if(w*d < 0){
            if(!--c[q[h]]) h++;
            w+=d, d=0;
        }
        if(c[r]) h++;
        if(d) c[r]++, w+=d;
        if(c[r]) q[t++]=r, ans+=c[r];
    }
    cout << ans << '\n';
}
