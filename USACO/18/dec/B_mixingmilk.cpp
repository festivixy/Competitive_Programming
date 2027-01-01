#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> capacity(3);
    vector<int> milk(3);
    for(int i = 0; i < 3; i++) cin >> capacity[i] >> milk[i];
   
    for(int i = 0; i < 100; i++){
        int b1 = i%3;
        int b2 = (i+1)%3;

        int amt = min(milk[b1], capacity[b2] - milk[b2]);
        milk[b1] -= amt; milk[b2] += amt;
    }
    cout << milk[0] << '\n' << milk[1] << '\n' << milk[2] << '\n';
}