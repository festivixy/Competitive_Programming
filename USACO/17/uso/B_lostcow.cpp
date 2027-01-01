#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y; cin >> x >> y;

    int pos = x; 
    int steps = 0;
    int offset = 1;
    int target = x + offset;

    while(pos != y){
        if(pos < y) pos++;
        else pos--;
        steps++;

        if(pos == target){
            offset *= -2;
            target = x + offset;
        }
    }

    cout << steps << '\n';
}