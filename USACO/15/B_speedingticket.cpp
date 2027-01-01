#include <bits/stdc++.h>
using namespace std;    

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<vector<int>> N(n, vector<int>(2));
    for(auto &x : N) cin >> x[0] >> x[1];

    vector<vector<int>> M(m, vector<int>(2));
    for(auto &x : M) cin >> x[0] >> x[1];

    int best = 0, m1 = 0, m2 = 0;
    while(m1 < n && m2 < m){
        int over = M[m2][1] - N[m2][1];
        best = max(best, over);
    
        N[m1][0]--;
        M[m2][0]--;

        if(N[m1][0]==0)m1++;
        if(N[m2][0]==0)m2++;
    }

    cout << best << '\n';
}
