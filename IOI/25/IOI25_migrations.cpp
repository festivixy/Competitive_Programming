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

const int N=10000, T[]={9800,9960,9985,9991,9995,9997,9998,9999,10000}, K[]={290,45,14,5,3};
const vs W[3]={{"01564","10734","24567","34724","33564"},{"023","123","523","501","405"},{"01","02","30","31","32"}};
const string E[3]={"0203121304","0102","01"};
static int p[N],U,V,D,c,w=-1,m;
static vi a={0}, b={0};

static int dis(int x,int y){
    int d = 0;
    for(; x != y; d++){
        if(x > y) x = p[x];
        else y = p[y];
    }
    return d;
}

static int cut(int v){
    if(c < 5){
        int k = K[c], n = (sz(a)+k-1)/k, t = 0;
        int x = find(all(a), U)-a.begin(), y = find(all(b), V)-b.begin();
        a.resize(n*k, -1), b.resize(n*k, -1);
        FOR(i,0,n) FOR(j, c ? 0 : i, n){
            if(v < 0 ? (x/k == i && y/k == j) : t == v){
                a = vi(a.begin()+i*k, a.begin()+i*k+k);
                b = vi(b.begin()+j*k, b.begin()+j*k+k);
                c++;
                return t;
            }
            t++;
        }
    }

    if(c == 5) a.insert(a.end(), b.begin(), b.begin()+3);
    const string& e = E[c-5];
    FOR(t,0,5){
        vi o;
        each(x,W[c-5][t]) o.pb(a[x-'0']);
        bool ok = t == v;
        if(v < 0) for(int j=0; j<sz(e); j+=2){
            int x = o[e[j]-'0'], y = o[e[j+1]-'0'];
            ok |= (x == U && y == V) || (x == V && y == U);
        }
        if(ok){
            a=o; c++;
            return t;
        }
    }
    return 0;
}

int send_message(int n,int i,int q){
    p[i]=q;
    int x = dis(i, U), y = dis(i, V);
    if(x > D) V=i, D=x;
    else if(y > D) U=i, D=y;

    a.pb(i), b.pb(i);
    if(i == T[c]){
        if(!c && U > V) swap(U, V);
        int t = cut(-1);
        if(t) w = i+(t-1)/4, m = (t-1)%4+1;
    }
    return i == w ? m : 0;
}

pii longest_path(vi h){
    a = {0}, b = {0};
    c = 0;
    FOR(i,1,sz(h)){
        a.pb(i), b.pb(i);
        if(i == T[c]){
            int v = 0;
            FOR(j,T[c],T[c+1]) if(h[j]) v = 4*(j-i)+h[j];
            cut(v);
        }
    }
    return {a[0], a[1]};
}

__attribute__((weak)) int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;cin >> n;
    vi h(n);
    FOR(i,1,n){
        int q; cin >> q;
        h[i] = send_message(n, i, q);
    }

    FOR(i,1,n) cout << h[i]<<' ';
    cout << '\n';
    pii r = longest_path(h);
    cout << r.f << ' ' << r.s << '\n';
}