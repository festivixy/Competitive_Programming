#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, cnt = 0; cin >> n >> k;
    while(n--){
        string s; cin >> s; cnt += s.length();
        if(cnt > k){
            cout << '\n' << s; 
            cnt = s.length();
        } else{
            if(cnt > s.length()){
                cout << ' ' << s;
            } else {
                cout << s;
            }
        }
    }
    return 0;
}