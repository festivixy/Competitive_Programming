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

const int N=100005;
int st[N]; ll g[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("balance.in","r",stdin);
    freopen("balance.out","w",stdout);

    int n; cin >> n;
    int m = 0;
    FOR(i,0,n+2){
        if(i && i <= n) cin >> g[i];
        while(m > 1){
            int a = st[m-2], b = st[m-1];
            if((g[b]-g[a])*(i-a) > (g[i]-g[a])*(b-a)) break;
            m--;
        }
        st[m++]=i;
    }

    int j = 0;
    FOR(i,1,n+1){
        if(st[j+1] < i) j++;
        int l = st[j], r = st[j+1];
        cout << 100000ull*(g[l]*(r-i)+g[r]*(i-l))/(r-l) << '\n';
    }


}