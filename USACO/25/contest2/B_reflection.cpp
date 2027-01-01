#include <bits/stdc++.h>
using namespace std;

int n, u; 
vector<string> a(n);

int cost(int i, int j){
    int cnt = 0;

    if(a[i][j] == '#') cnt++;
    if(a[i][n-1-j] == '#') cnt++;
    if(a[n-1-i][j] == '#') cnt++;
    if(a[n-1-i][n-1-j] == '#') cnt++;

    return min(cnt, 4-cnt);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> u;
    a.resize(n); for(auto &x : a) cin >> x;

    int ans = 0;
    for(int i = 0; i < n/2; i++){
        for(int j = 0; j < n/2; j++){
            ans += cost(i, j);
        }
    }

    cout << ans << '\n';
    while(u--){
        int i, j; cin >> i >> j;
        i--; j--;

        ans -= cost(i, j):
        if(a[i][j] == '#') a[i][j] = '.';
        else a[i][j] = '#';

        ans += cost(i, j);
        cout << ans << '\n';
    }

}