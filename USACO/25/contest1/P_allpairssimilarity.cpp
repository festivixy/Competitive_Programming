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

const int N=5e5+5,P=1e9+7;
int a[N];
ll d[2][1<<20],inv[21],w[21];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k; cin >> n >> k;
    FOR(i,0,n){
        cin >> a[i];
        d[0][a[i]]++;
        d[1][a[i]] += __builtin_popcount(a[i]);
    }

    inv[1]=1;
    FOR(i,2,k+1) inv[i] = (P-P/i)*inv[P%i]%P;
    w[k]=inv[k];
    FORR(u,1,k) w[u] = w[u+1]*(k-u)%P*inv[u]%P;

    FOR(t,0,2){
        ll *b=d[t];
        FOR(i,0,k) FOR(m,0,1<<k) if(m>>i&1) b[m] += b[m^1<<i];
        FOR(m,0,1<<k) b[m] = b[m]*w[__builtin_popcount(m)]%P;
        FOR(i,0,k) FOR(m,0,1<<k) if(m>>i&1) b[m^1<<i] += b[m];
    }

    FOR(i,0,n) cout << (d[0][a[i]]%P*__builtin_popcount(a[i])+d[1][a[i]]+P-n)%P << '\n';
}
