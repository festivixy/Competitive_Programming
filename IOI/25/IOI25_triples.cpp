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

const int B=450;

ll count_triples(vi h){
    int n = sz(h);
    ll cnt = 0;
    vvi p(n);
    auto go=[&](int l,int r,int d){
        int c = r-l;
        if(d < c) cnt += (h[l+d] == c-d) + (2*d != c && h[r-d] == c-d);
    };

    FOR(x,0,n){
        int l = x-h[x], r = x+h[x];
        if(r < n){
            int c = h[r];
            go(x, r, c);
            if(c > h[x] && c != 2*h[x] && x+c < n) cnt += h[x+c] == c-h[x];
            p[r].pb(x);
        }
        if(l >= 0){
            go(l, x, h[l]);
            if(sz(p[l]) <= B) each(i,p[l]) cnt += h[i+h[x]] == x-i;
        }
        if(sz(p[x]) > B) FOR(j,0,n){
            int i = x+j-h[j];
            if(i < 0 || (i&1)) continue;
            i >>= 1;
            int k = i+h[j];
            if(k < n && h[i] == x-i && h[k] == k-x){
                cnt++;
            }
        }
    }
    return cnt;
}

vi construct_range(int M,int K){
    vi h(M,1), g(M), fr(2*M), a;
    fill(fr.begin()+1, fr.begin()+M, 1);
    int t=0;
    do{
        each(u,a){
            int x = u+t;
            if(!fr[x]) continue;
            fr[x] = 0, h[x] = abs(u-t);
            each(v,a) if(v <= x) g[x-v]--;
        }
        a.pb(t);
        g[t]=-1e9;

        int b = 0;
        FOR(c,0,M){
            g[c] += fr[c+t];
            if(g[c] > g[b]) b=c;
        }
        t = b;
    }while(g[t] > 0);

    ll cnt = count_triples(h);
    while(cnt < K) FOR(i,0,M) FOR(j,1,M){
        int u = h[i]; h[i]=j;
        ll c = count_triples(h);
        if(c > cnt) cnt = c;
        else h[i] = u;
    }
    return h;
}

__attribute__((weak)) int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int o, n; cin >> o >> n;
    if(o == 1){
        vi h(n);
        each(x,h) cin >> x;
        cout << count_triples(h) << '\n';
        return 0;
    }
    int k;cin >> k;
    vi h = construct_range(n, k);

    cout << sz(h) << '\n';
    FOR(i,0,sz(h)) cout << h[i]<<' ';
    cout << '\n';
}