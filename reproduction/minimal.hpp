
#include <bits/stdc++.h>
using namespace std;
using I=unsigned;
using U=uint64_t;
int bc(I a){return __builtin_popcount(a);}
int ct(I a){return __builtin_ctz(a);}
#define EACH(i,S) for(int i=0,_t##i=(S);_t##i&&(i=ct(_t##i),1);_t##i&=_t##i-1)
int in[7],out[7],dg[7],sizeout[7],atr[7],reqA,okW[128],nW;
I base;
int edge[128][7];
bool init(){
 int q=127,k=0;reqA=0;base=0;
 for(int i=0;i<7;i++){
   in[i]=0;sizeout[i]=bc(out[i]);if(!sizeout[i])reqA|=1<<i;
   for(int u=0;u<7;u++)if(out[u]>>i&1)in[i]|=1<<u;
   dg[i]=bc(in[i]);k+=dg[i]==3;
   base|=(dg[i]<2?0:dg[i]==2?1:129)<<i;
   for(int x=0;x<128;x++)edge[x][i]=bc(in[i]&x);
 }
 if(k>1)return false;
 while(q){
   int t=q;EACH(i,t)if(bc(q&out[i])<2)q^=1<<i;
   if(q==t)return false;
 }
 nW=0;for(int i=0;i<128;i++)if(bc(i)>=4&&(i&reqA)==reqA)okW[nW++]=i;
 return true;
}
// Store for each vertex whether its required upper bound is >=2 and >=3.
vector<int> mins;
bool dominate(int m){for(int x:mins)if((x&m)==x)return true;return false;}
void allorders(int pre,int e,int m){
 if(dominate(m))return;
 if(pre==127){
    int i=0;for(int x:mins)if((x&m)!=m)mins[i++]=x;
    mins.resize(i);mins.push_back(m);return;
 }
 EACH(v,127^pre){
    int b=edge[pre][v],p=max(dg[v],b+e);
    if(p<=3)allorders(pre|1<<v,p-b,m|((p<2?0:p==2?1:129)<<v));
 }
}
void minimal(){mins.clear();allorders(0,0,base);}
bool viableW(int a,int b){
 int z=0;
 for(int i=0;i<7;i++){
    int k=3-sizeout[i]-(a>>i&1)-(b>>i&1);if(k<0||k>1)return false;z+=k;
 }
 return z>=4;
}

