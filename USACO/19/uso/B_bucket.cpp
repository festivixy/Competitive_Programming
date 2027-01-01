    #include <bits/stdc++.h>
    using namespace std;

    int main(){
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        int bx, by, rx, ry, lx, ly;
        for(int i = 0; i < 10; i++){
            string s; cin >> s;
            for(int j = 0; j < 10; j++){
                if(s[j]=='B'){ bx = i, by = j; }
                if(s[j]=='R'){ rx = i, ry = j; }
                if(s[j]=='L'){ lx = i, ly = j; }
            }
        }

        int br = abs(rx-bx)+abs(ry-by);
        int bl = abs(lx-bx)+abs(ly-by);
        int rl = abs(lx-rx)+abs(ly-ry);

        if((bx == lx || by == ly) && bl == br + rl) cout << bl + 1 << '\n';
        else cout << bl - 1 << '\n';

    }