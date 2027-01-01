#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t; cin >> s >> t;
    
    string ans;
    
    for(char c : s){
        ans += c;
        
        if(ans.size() >= t.size(){
            int idx = ans.size() - t.size();
            if(ans.compare(idx, t.size(),t) == 0){
                ans.resize(idx);
            }
        }
    }
    cout << ans << '\n';
}