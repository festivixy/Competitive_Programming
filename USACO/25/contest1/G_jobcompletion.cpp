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

const int N=2e5+5;
pll a[N];

void solve(){
    int n; cin >> n;
    FOR(i,0,n){
        cin >> a[i].f >> a[i].s;
        a[i].f += a[i].s;
    }
    sort(a, a+n);

    priority_queue<ll> pq;
    ll cur=0;
    FOR(i,0,n){
        cur += a[i].s;
        pq.push(a[i].s);
        if(cur > a[i].f){
            cur -= pq.top();
            pq.pop();
        }
    }
    cout << sz(pq) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t; cin >> t;
    while(t--) solve();
}
