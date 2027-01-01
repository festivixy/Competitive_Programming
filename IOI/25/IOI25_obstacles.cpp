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

const int N=200005;
static int h[N],lo[N],hi[N],mn[18][N],mx[18][N],up[3][18][N];

static int low(int l,int r){
    int k = __lg(r-l+1), x = mn[k][l], y = mn[k][r-(1<<k)+1];
    return h[y] < h[x] ? y : x;
}

void initialize(vi t,vi a){
    int n = sz(t), m = sz(a);
    vi p(n+1);
    FOR(i,0,n){
        p[i+1] = max(p[i], t[i]);
        if(i) t[i] = min(t[i], t[i-1]);
    }

    FOR(i,0,m) h[i]=mx[0][i]=a[i], mn[0][i]=i;
    FOR(k,1,18) for(int i=0; i+(1<<k)<=m; i++){
        int j = i+(1<<(k-1)), x = mn[k-1][i], y = mn[k-1][j];
        mn[k][i] = h[y] < h[x] ? y : x;
        mx[k][i] = max(mx[k-1][i], mx[k-1][j]);
    }

    FOR(i,0,m){
        int x = p[lower_bound(all(t), h[i], greater<int>())-t.begin()];
        int l = i, r = i+1;
        FORR(k,0,18){
            if(l >= (1<<k) && mx[k][l-(1<<k)] < x) l -= 1<<k;
            if(r+(1<<k) <= m && mx[k][r] < x) r += 1<<k;
        }
        r--;
        lo[i]=l, hi[i]=r;
        up[0][0][i] = low(l, r);
        up[1][0][i] = low(i, r);
        up[2][0][i] = low(l, i);
    }
    FOR(q,0,3) FOR(k,1,18) FOR(i,0,m) up[q][k][i] = up[q][k-1][up[q][k-1][i]];
}

bool can_reach(int L,int R,int S,int D){
    auto ok=[&](int q,int x){
        return (q == 1 || lo[x] >= L) && (q == 2 || hi[x] <= R);
    };
    auto go=[&](int q,int x){
        FORR(k,0,18) if(ok(q, up[q][k][x])) x = up[q][k][x];
        return ok(q, x) ? up[q][0][x] : x;
    };
    auto fin=[&](int x){
        x = go(0, x);
        if(ok(0, x)) return x;
        int q = lo[x] < L ? 1 : 2;
        x = go(q, low(max(lo[x], L), min(hi[x], R)));
        return ok(q, x) ? x : low(L, R);
    };
    return fin(S) == fin(D);
}

__attribute__((weak)) int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vi t(n), a(m);
    each(x,t) cin >> x;
    each(x,a) cin >> x;
    initialize(t, a);

    int q;cin >> q;
    while(q--){
        int l, r, x, y; cin >> l >> r >> x >> y;
        cout << can_reach(l, r, x, y) << '\n';
    }
}