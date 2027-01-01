#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, k; cin >> m >> n >> k;

    vector<string> s(n); for(auto &x : s) cin >> x;
    for(int i = 0; i < m; i++){
        for(int j = 0; j < k; j++){
            for(int t = 0; t < n, t++){
                for(int v = 0; v < k; v++){
                    cout << s[i][j];
                }
            }
            cout << '\n';
        }
    }
}