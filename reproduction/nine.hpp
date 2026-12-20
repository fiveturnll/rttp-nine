
#include "minimal.hpp"
int deck[280][3], nd;
void build9(){
 for(int a=1;a<256;a++)if(bc(a)==3)for(int b=a+1;b<256;b++)if(!(a&b)&&bc(b)==3){
   int c=511^a^b;
   assert(c>b);deck[nd][0]=a;deck[nd][1]=b;deck[nd++][2]=c;
 }
 assert(nd==280);
}
constexpr int X=7,Y=8,TX=7<<7,TY=7<<10,M=1<<13,full=M*2-1;
int hit[9],pa[3],pb[3],mask0[14],up9[7],down9[7],seq[14],seen9[16384][16],idx9=0;
long long nodes9=0,solves9=0;
int a9,b9;
void init9(int wa,int wb,int m){
 for(int i=0;i<9;i++)hit[i]=M;
 for(int i=0;i<7;i++){
    mask0[i]=out[i]|((wa>>i&1)<<7)|((wb>>i&1)<<8);
    EACH(v,mask0[i])hit[v]|=1<<i;
    up9[i]=1+(m>>i&1)+(m>>(i+7)&1);down9[i]=max(1,dg[i]);
 }
 if(reqA==127)down9[0]=up9[0]=0;
 a9=7-bc(wa);b9=7-bc(wb);mask0[13]=511;
}
bool walk9(int left,int a,int b,int dep){
 if(!left)return true;
 if(seen9[left][a*4+b]==idx9)return false;
 seen9[left][a*4+b]=idx9;nodes9++;
 int avail=left,urgent=0;
 if(a==3){avail&=~hit[X];urgent|=TX;}
 if(b==3){avail&=~hit[Y];urgent|=TY;}
 if(!a&&(left&TX)!=TX)avail&=~TX;
 if(!b&&(left&TY)!=TY)avail&=~TY;
 EACH(i,left&127){
    int p=bc(hit[i]&~left);
    if(p==up9[i])avail&=~hit[i],urgent|=1<<i;
    if(p<down9[i])avail&=~(1<<i);
 }
 while(avail){
    int t=ct(urgent&avail?urgent&avail:avail);
    avail^=1<<t;
    seq[dep]=t;
    int u=(TX>>t&1)?0:a+(mask0[t]>>7&1);
    int v=(TY>>t&1)?0:b+(mask0[t]>>8&1);
    if(walk9(left^(1<<t),u,v,dep+1))return true;
 }
 return false;
}
bool find9(int i,int j){
 for(int u=0;u<9;u++)hit[u]&=~(TX|TY);
 for(int k=0;k<3;k++){
   int d=deck[i][k];mask0[k+7]=(d&127)|((d&128)<<1);
   d=deck[j][k];mask0[k+10]=(d&127)|(d>>8<<7);
   EACH(z,mask0[k+7])hit[z]|=1<<(k+7);
   EACH(z,mask0[k+10])hit[z]|=1<<(k+10);
 }
 idx9++;solves9++;
 return walk9(full,a9,b9,0);
}
void readlib0(int n,ifstream&r,vector<int>&profiles){
 int i,v,m; r>>i;assert(n==i);
 for(int j=1;j<8;j++)r>>v;
 r>>m;profiles.resize(m);
 for(int&a:profiles)r>>a;
}
