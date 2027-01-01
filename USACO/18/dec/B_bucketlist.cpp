#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> used(1001, 0);
    
    for(int i = 0; i < n; i++){
        int s,f,b; cin >> s >> f >> b;

        for(int t = s; t < f; t++){
            used[t] += b;
        }
    }
    
    int best = 0;   
    for(int buckets : used){
        if(buckets > best) best = buckets;
    }
    cout << best << '\n';
}