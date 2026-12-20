#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
constexpr int all=1023;
inline int bc(int s){return __builtin_popcount(s);}
inline int ct(int s){return __builtin_ctz(s);}
#define EACH(i,S) for(int i=0,yy##i=(S);yy##i&&(i=ct(yy##i),true);yy##i&=yy##i-1)
int decks[10][280][3],ns[10];
inline U rep(int m){U x=0;EACH(i,m)x|=1ull<<(i*4);return x;}
constexpr U low=0x1111111111ull,top=8*low;
void init(){
 for(int u=0;u<10;u++){
   int t=all^(1<<u);
   for(int a=1;a<1024;a++)if(bc(a)==3&&!(a&~t))
   for(int b=a+1;b<1024;b++)if(bc(b)==3&&!(b&~(t^a))&&b<(t^a^b)){
      int*p=decks[u][ns[u]++];
      p[0]=a;p[1]=b;p[2]=t^a^b;
   }
   assert(ns[u]==280);
 }
}
