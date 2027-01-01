#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<vector<string>> a(n, vector<string>(2)); for(auto &x : a) cin >> x[0] >> x[1];

    vector<int> w(26);
    for(int i = 0; i < n; i++){
        vector<int> first(26), second(26);

        for(char c : a[i][0]){
            first[c - 'a']++;
        }
        for(char c : a[i][1]){
            second[c - 'a']++;
        }
        for(int j = 0; j < 26; j++){
            w[j] += max(first[j], second[j]);
        }
    }

    for(int i = 0; i < 26; i++){
        cout << w[i] << '\n';
    }
    return 0;
}