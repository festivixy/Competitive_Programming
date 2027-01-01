#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> a(n); for(auto &x : a) cin >> x; for(auto &x : a) x--;
    vector<int> cows(n); for(auto &x : cows) cin >> x;

    for(int i = 0; i < n; i++){
        int pos = i;
        for(int j = 0; j < 3; j++) pos = a[pos];
        cout << cows[pos] << '\n';  
    }
    return 0;
}