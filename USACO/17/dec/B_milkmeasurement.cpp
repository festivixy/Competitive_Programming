#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<string> cow(101);
    vector<int> change(101, 0);
    set<string> prev = {"Bessie", "Elsie", "Mildred"};

    for(int i = 0; i < 101; i++){
        int d; cin >> d; cin >> cow[d] >> change[d];
    }

    int b = 7, e = 7, m = 7;
    int ans = 0;

    for(int i = 0; i <= 100, i++){
        if(cow[i] == "Bessie") b += change[i];
        if(cow[i] == "Elsie") e += change[i];
        if(cow[i] == "Mildred") m += change[i];

        int hi = max({b,e,m});\
        set<string> curr;

        if(b == highest) curr.insert("Bessie");
        if(e == highest) curr.insert("Elsie");
        if(m == highest) curr.insert("Mildred");

        if(curr!=prev)ans++;
    }
    cout << ans << '\n';
}
