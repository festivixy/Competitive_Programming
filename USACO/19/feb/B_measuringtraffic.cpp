#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<string> type(n); vector<int> l(n), r(n);
    for(int i=0;i<n;i++){
        cin >> type[i] >> l[i] >> r[i];
    }
    
    int low = 0, hi = 1e9;

    for(int i = n-1; i >= 0; i--){
        if(type[i] == "on"){
            low = max(0, low - r[i]);
            hi -= l[i];
        }else if(type[i] == "off"){
            low += l[i];
            hi += r[i];
        }else{
            low = max(low, l[i]);
            hi = min(hi, r[i]);
        }
    }

    cout << low << ' ' << hi << '\n';

    low = 0;
    hi = 1e9;
    
    for(int i=0;i<n;i++){
        if(type[i] == "on"){
            low += l[i]; hi += r[i];
        }else if(type[i] == "off"){
            low = min(0, low -= r[i]);
            hi -= l[i];
        }else {
            low = max(low, l[i]);
            hi = min(hi, r[i]);
        }
    }
    cout << low << ' ' << hi << '\n';
}