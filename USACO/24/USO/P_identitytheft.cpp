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

const int N=1e6+5;
int t[N][2],c[N],d[N];
priority_queue<int,vi,greater<int>> q[N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k=1; cin >> n;
    while(n--){
        string a; cin >> a;
        int v=0;
        each(x, a){
            int &u=t[v][x-'0'];
            if(!u) d[u=k++]=d[v]+1;
            v=u;
        }
        c[v]++;
    }

    ll ans=0;
    FORR(v,0,k){
        auto [x, y]=t[v];
        if(!x || !y){
            if(x || y) q[v].swap(q[x|y]);
            q[v].push(2*(d[v]+(x || y)));
        }else{
            if(sz(q[x]) < sz(q[y])) swap(x,y);
            q[v].swap(q[x]);
            for(; !q[y].empty(); q[y].pop()) q[v].push(q[y].top());
        }
        while(c[v]--){
            int w=q[v].top();
            q[v].pop();
            ans+=w/2-d[v];
            if(w&1) q[v].push(w+2),q[v].push(w+2);
            else q[v].push(w+5);
        }
    }
    cout << ans << '\n';
}
