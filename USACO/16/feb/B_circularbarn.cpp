#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> r(n); for(auto &x : r) cin >> x;

    int num = 1e9;
    for(int i = 0; i < n; i++){
        int sum = 0;
        
        for(int j = 0; j < n; j++){
            sum += r[j] * j;
        }

        num = min(num, sum);
        rotate(r.begin(), r.begin() + 1, r.end());
    }
    cout << num << '\n';
}