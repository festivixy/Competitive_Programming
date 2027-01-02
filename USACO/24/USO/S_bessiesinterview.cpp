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

const int N=3e5+5;
ll b[N],e[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k; cin >> n >> k;
    priority_queue<ll,vll,greater<ll>> q;
    FOR(i,0,n){
        if(i >= k) b[i]=q.top(), q.pop();
        cin >> e[i];
        q.push(e[i]+=b[i]);
    }
    cout << q.top() << '\n';

    set<ll> g={q.top()};
    string a(k,'0');
    FORR(i,0,n) if(g.find(e[i]) != g.end()){
        if(i < k) a[i]='1';
        else g.insert(b[i]);
    }
    cout << a << '\n';
}
