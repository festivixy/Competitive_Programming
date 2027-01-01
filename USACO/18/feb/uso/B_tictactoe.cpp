#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> a(3);
    for(auto &x : a) cin >> x;

    set<set<char>> winners;
    set<char> d1, d2;

    for(int i = 0; i < 3; i++){
        set<char> row, col;

        for(int j = 0; j < 3; j++){
            row.insert(a[i][j]);
            col.insert(a[j][i]);
        }

        winners.insert(row);
        winners.insert(col);

        d1.insert(a[i][i]);
        d2.insert(a[i][2-i]);
    }

    winners.insert(d1);
    winners.insert(d2);

    int single = 0, team = 0;

    for(auto &s : winners){
        if(s.size() == 1) single++;
        if(s.size() == 2) team++;
    }

    cout << single << '\n' << team << '\n';
}