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

const int N = 3e5+5, V=1e6+5;
int a[N],m[N],b[V];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; ll k;cin >> n >> k;
    FOR(i,0,n) cin >> a[i];

    int z = 0, l=0;
    FORR(i,0,n){
        if(!a[i]){
            z++;
            continue;
        }
        int c = 0;
        for(int x = a[i]-1; x; x&=x-1) c+=b[x];
        for(int x=a[i]; x < V; x+=x&-x) b[x]++;
        l = max(l, c);
        m[c+z]=max(m[c+z], a[i]);
    }

    int c = n, cur=0;
    for(; c > l; c--){
        cur = max(cur, m[c]);
        if(cur > k) break;
        k-=cur;
    }

    cout << c << '\n';
}