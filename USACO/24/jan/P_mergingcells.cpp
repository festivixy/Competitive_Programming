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

const int N=5005,P=1e9+7;
int d[N][N],c[N],e[N],p[N];
ll inv[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    inv[1]=1;
    FOR(i,2,n) inv[i]=(P-P/i)*inv[P%i]%P;
    FOR(i,1,n+1){
        cin >> p[i];
        p[i]+=p[i-1];
    }

    auto add=[&](int &x,int y){
        if((x += y) >= P) x-=P;
    };
    c[n]=1;
    FOR(l,1,n+1){
        int w=0, k=n;
        FORR(r,l,n+1){
            add(c[r],d[l][r]), add(w,e[r]);
            e[r]=0;
            if(l==r){
                cout << (w+c[r])%P << '\n';
                break;
            }
            int v=(w+c[r])*inv[r-l]%P;
            k = min(k,r);
            while(k > l && 2*p[k-1] > p[r]+p[l-1]) k--;
            add(e[r-1],v), add(e[k-1],P-v);
            add(c[r],v), add(d[k+1][r],P-v);
        }
        if(l==1) c[n]=(c[n]+P-1)%P;
    }
}
