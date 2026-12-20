#include<bits/stdc++.h>
using namespace std;
using U=uint32_t;using L=long long;
constexpr U ONE=0x1111111,HI=ONE*8,all=127;
inline int ct(U x){return __builtin_ctz(x);}
inline int bc(U x){return __builtin_popcount(x);}
#define EACH(i,S) for(U i=0,_s##i=(S); _s##i&&(i=ct(_s##i),true); _s##i&=_s##i-1)
inline U wide(U m){U x=0;EACH(i,m)x|=1u<<(4*i);return x;}
U rng0=53516;
inline U rnd(){rng0^=rng0<<13;rng0^=rng0>>17;rng0^=rng0<<5;return rng0;}
struct Rect{U a[7];};
int fuel,word[14],act[7],ns[7],dg[7],out[7],data0[7][10],occ[7][7],size0;
U w[7][10],r0[7],trip[14],dest[14],vhit[7],rel[7][128],legal[7][128];
L total,tries,queries,found,tests;
int cap[7];U extra;
int pick(U x){int k=rnd()%14;return (x>>k)?k+ct(x>>k):ct(x);}
bool search0(U left,U ready,U h,U z,int i){
 if(!left)return true;
 if(--fuel<0)return false;
 U full=HI&~(h+7*ONE),m=left&ready;
 EACH(x,full)m&=~vhit[x/4];
 U urgent=0;EACH(x,full)urgent|=3u<<(x/4*2);
 while(m){
   int j=pick(m&urgent?m&urgent:m);m^=1<<j;
   int u=j>>1;U d=1<<(u*4),a=(h-trip[j])|3*d,b=z+trip[j]-3*d;
   U ok=(ready&~(3u<<(2*u)));
   
   U g=HI&(b+5*ONE-extra)&~(a+5*ONE);
   EACH(x,g)ok|=3<<(x/4*2);
   word[i]=j;
   if(search0(left^(1<<j),ok,a,b,i+1))return true;
   if(fuel<0)return false;
 }
 return false;
}
void prepare(){extra=0;
 for(int i=0;i<7;i++){
    dg[i]=0;for(int j=0;j<7;j++)dg[i]+=out[j]>>i&1;
    bool special=(i==0&&all_of(out,out+7,[](int a){return !a;}));cap[i]=special?3:min(2,3-dg[i]);if(!dg[i]&&!special)extra|=1u<<(4*i);assert(cap[i]>=0);
    r0[i]=all^(1<<i)^out[i];ns[i]=0;
    for(int t=r0[i];t;t=(t-1)&r0[i])if(t>(t^r0[i])&&bc(t)<=3&&bc(t^r0[i])<=3){
       data0[i][ns[i]]=t;w[i][ns[i]++]=wide(t);
    }
    assert(ns[i]==(bc(r0[i])==4?7:10));

 }
}
bool solve(Rect z,int lim){
 for(int i=0;i<7;i++){
   int a=ct(z.a[i]);act[i]=a;
   dest[i*2]=data0[i][a];dest[i*2+1]=r0[i]^data0[i][a];
   trip[i*2]=w[i][a];trip[i*2+1]=wide(dest[i*2+1]);vhit[i]=0;
 }
 for(int j=0;j<14;j++){EACH(v,dest[j])vhit[v]|=1u<<j;}
 queries++;
 for(int k=0;k<lim;k++){
    tries++;fuel=65;
    if(search0(16383,16383,3*ONE,3*ONE,0))return true;
 }
 return false;
}
int acts[7],bits[7][3][3],have[7][3],g0[7][7][2],first0[7];
int gapbounds[7][2],hard[7];
void matrix(){
  int p[7]={},seen=0;
  memset(bits,0,sizeof bits);memset(have,0,sizeof have);
  for(int i=0;i<14;i++){
    int j=word[i],u=j>>1;
    assert(0<=j&&j<14&&!(seen>>j&1));seen|=1<<j; if(p[u]==0){acts[u]=dest[j];first0[u]=j;}
    EACH(v,r0[u])g0[u][v][p[u]]=p[v];
    EACH(v,dest[j])++have[v][p[v]];
    p[u]++;
  }
  for(int i=0;i<7;i++){
    assert(have[i][0]<=3&&have[i][1]>=1&&have[i][1]<=3&&have[i][2]<=cap[i]);
    EACH(v,r0[i]){
        int a=g0[i][v][0],b=g0[i][v][1];
        int from=acts[i]>>v&1?a:b,to=from==b?a:b;
        bits[v][from][to]|=1<<i;
    }
  }
}
U tables[7][10][128];
void make(){
 for(int i=0;i<7;i++)for(int j=0;j<ns[i];j++){
   int a=data0[i][j];
   for(int f=0;f<128;f++){
     int mask=0;for(int k=0;k<ns[i];k++)if(!((data0[i][k]^a)&f)||!((data0[i][k]^a^127)&f))mask|=1<<k;
     tables[i][j][f]=mask;
   }
 }
}
inline U hits(int i,int f){return tables[i][act[i]][f];}
int lowh[7],highh[7];
Rect enlarge(Rect z,int shift=0){
 int lock[7]={};
 Rect r=z;
 for(int j=0;j<7;j++){
   int v=(j+shift)%7;int b=1<<v;
   int blocked[3]={};
   int necessary=!(bits[v][1][1]);
   auto forbid=[&](int choices,int n,bool take){
       while(n-->0){
         int t=-1,val=-10000000;U m=0;
         EACH(u,choices){
            int next=hits(u,lock[u]|b)&r.a[u];
            int p=bc(next)*90/bc(r.a[u])+((!take&&necessary&&g0[u][v][(acts[u]>>v&1)?0:1]==1)?50:0)+(lock[u]?10:0);
            if(p>val){val=p;t=u;m=next;}
         }
         assert(t>=0);lock[t]|=b;r.a[t]=m;choices^=1<<t;
         int h=g0[t][v][(acts[t]>>v&1)?0:1];if(h==1)necessary=false;
       }
   };
   for(int a=0;a<3;a++){
     int from=bits[v][(a+1)%3][a]|bits[v][(a+2)%3][a];
     int cnt=bc(from)+have[v][a]-(a==2?cap[v]:3);
     if(cnt>0)forbid(from,cnt,false);
   }
   if(necessary)forbid(bits[v][1][0]|bits[v][1][2],1,true);
 }
 // Independent upper and lower bounds over all reorientations consistent with locked incidences.
 for(int v=0;v<7;v++){
    int low1=0,high[3]={};lowh[v]=0;
    for(int u=0;u<7;u++)if(r0[u]>>v&1){
       int a=g0[u][v][0],b=g0[u][v][1];
       if(lock[u]>>v&1){a=b=(acts[u]>>v&1?a:b);}
       high[a]++;if(b!=a)high[b]++;
       low1+=a==1&&b==1;lowh[v]+=a==2&&b==2;
    }
    highh[v]=high[2];assert(high[0]<=3&&high[1]<=3&&high[2]<=cap[v]&&low1>=1);
    assert(r.a[v]==hits(v,lock[v])&&r.a[v]>>act[v]&1);
 }
 return r;
}
int largest=0,mx=0;
