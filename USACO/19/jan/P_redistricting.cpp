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

const int N=300005;
int dq[N]; ll w[N]; char c[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("redistricting.in","r",stdin);
    freopen("redistricting.out","w",stdout);

    int n, k;cin >> n >> k;
    cin >> (c+1);

    int h = 0, t = 0, p = n;
    w[0] = n; dq[t++]=0;
    FOR(i,1,n+1){
        p += c[i]=='H' ? 1 : -1;
        if(dq[h] < i-k) h++;
        ll cur = w[dq[h]];
        w[i] = ((cur>>20) + ((cur&1048575) >= p))<<20 | p;
        while(h < t && w[dq[t-1]] >= w[i]) t--;
        dq[t++]=i;
    }


    cout << (w[n]>>20) << '\n';
}