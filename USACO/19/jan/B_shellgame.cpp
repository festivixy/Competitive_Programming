#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> pos(3);
    vector<int> cnt(3, 0);

    for(int i = 0; i < 3; i++) pos[i] = i;
    
    for(int i = 0; i < n; i++){
        int a, b, g; cin >> a >> b >> g;
        a--; b--; g--; 
        swap(pos[a], pos[b]);
        cnt[pos[g]]++;
    }

    cout << max(pos[0], pos[1], pos[2])

}