#include "towns.h"
#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(int i=(a);i<(b);++i)
#define FORR(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define all(x) begin(x),end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int,int> pii;
const int N=115;

static int mem[N][N];
static int da[N],db[N],ad[N];

static int qd(int i,int j){
    if(i==j) return 0;
    int&r=mem[min(i,j)][max(i,j)];
    if(r<0) r=getDistance(i,j);
    return r;
}

static bool sm(int x,int y,int t){ return da[x]+da[y]-2*t>qd(x,y); }

static bool heavy(vector<int>&g,int t,int h,int lo){
    int m=sz(g);
    if(lo>=m) return false;
    vector<int> dead(g.begin(),g.begin()+lo),rest(g.begin()+lo,g.end());
    vector<pii> blk,dp;
    int k=sz(rest);
    for(int i=0;i+1<k;i+=2){
        if(sm(rest[i],rest[i+1],t)) blk.push_back({rest[i],rest[i+1]});
        else dp.push_back({rest[i],rest[i+1]});
    }
    if(k&1) dead.push_back(rest.back());

    vector<int> stk; vector<pii> cc;
    for(auto&e:blk){
        if(stk.empty()){ stk.push_back(e.first); continue; }
        if(sm(stk.back(),e.first,t)) stk.push_back(e.first);
        else{ cc.push_back({stk.back(),e.first}); stk.pop_back(); }
    }
    if(stk.empty()) return false;

    int c=stk.back(),s=2*sz(stk),rem=2*sz(cc)+sz(dp)+sz(dead); // rem=max towns of comp(c) still unresolved
    for(auto&e:cc){
        if(s>h) return true;
        if(s+rem<=h) return false;
        rem-=2;
        if(sm(c,e.first,t)) s+=2;
        else if(sm(c,e.second,t)) s+=2;
    }
    for(auto&e:dp){
        if(s>h) return true;
        if(s+rem<=h) return false;
        --rem;
        if(sm(c,e.first,t)) ++s;
        else if(sm(c,e.second,t)) ++s;
    }
    for(int x:dead){
        if(s>h) return true;
        if(s+rem<=h) return false;
        --rem;
        if(sm(c,x,t)) ++s;
    }
    return s>h;
}

int hubDistance(int n,int sub){
    memset(mem,-1,sizeof mem);

    int b=0;
    da[0]=0;
    FOR(i,1,n){ da[i]=qd(0,i); if(da[i]>da[b]) b=i; }
    int dm=da[b],dia=0;
    FOR(i,0,n){ db[i]=qd(b,i); dia=max(dia,db[i]); }
    // FOR(i,0,n) dv[i]=qd(v,i);
    FOR(i,0,n) ad[i]=(da[i]+dm-db[i])>>1; // offset of i's branch point from town 0

    int R=INT_MAX;
    FOR(i,0,n) if(i!=0&&i!=b) R=min(R,max(dm-ad[i],dia-dm+ad[i]));
    if(sub<=2) return R;

    int h=n/2;
    FOR(i,0,n){
        if(i==0||i==b) continue;
        int t=ad[i];
        if(max(dm-t,dia-dm+t)!=R) continue;
        bool dup=false;
        FOR(j,0,i) if(j!=0&&j!=b&&ad[j]==t) dup=true;
        if(dup) continue;

        int pre=0,suf=0;
        vector<int> g;
        FOR(j,0,n){
            if(ad[j]<t) pre++;
            else if(ad[j]>t) suf++;
            else g.push_back(j);
        }
        if(pre>h||suf>h) continue;
        if(sz(g)<=h) return R;
        if(sub==4) continue;
        if(!heavy(g,t,h,abs(pre-suf))) return R;
    }
    return -R;
}