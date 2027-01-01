#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    int x = 0, y = 0, t = 0, ans = 1e9;

    map<pair<int,int>, int> last;
    last[{0,0}] = 0;

    for(int i = 0; i < n; i++){
        char ch; int s; 
        cin >> ch >> s; 

        for(int j = 0; j < s; j++){
            if(ch == 'N')y++;
            if(ch == 'E')x++;
            if(ch == 'S')y--;
            if(ch == 'W')x--;

            t++;

            if(last.count({x,y})){
                int diff = t - last[{x,y}];
                ans = min(ans, diff);
            }
            last[{x,y}] = t;
        }
    }
    if(ans == 1e9) cout << -1;
    else cout << ans;

}