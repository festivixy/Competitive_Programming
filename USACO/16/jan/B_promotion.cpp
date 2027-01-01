#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<pair<int,int>> a(4); for (auto &x : a) cin >> x.first >> x.second;

    int p = a[3].second - a[3].first;
    int g = a[2].second - a[2].first;
    int s = a[1].second - a[1].first;

    int cg = g + p;
    int cs = s + cg;

    cout << cs << '\n' << cg << '\n' << p << '\n';
    return 0;

}