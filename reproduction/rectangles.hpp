#include "nine.hpp"
using D=bitset<280>;
D allparts[3][512],rem[280];
void pre(){
 build9();for(int i=0;i<280;i++)for(int j=0;j<3;j++){
  int a=deck[i][j];
  for(int k=a;k<512;k=(k+1)|a)allparts[j][k].set(i);
 }
}
D cover0(int a[3]){
 D h;
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)if(j!=i)h|=allparts[0][a[i]]&allparts[1][a[j]]&allparts[2][a[3-i-j]];
 return h;
}
int cap[3]={0,1,3};
int slot[2][7],aa[7],bb[7];
long long vol=0;
void clear9(int l,int r){
 int t[2]={},start[2][4]={{a9},{b9}},g[2][3]={},adj[2];
 int seen=0,b[7]={},n=0,e[2][3]={{256,256,256},{128,128,128}};
 for(int q=0;q<14;q++){
   int i=seq[q];int m=mask0[i];
   if(i<7){
      seen|=1<<i;aa[i]=t[0];bb[i]=t[1];b[i]=bc(in[i]&seen)+n;
      for(int z=0;z<2;z++)start[z][t[z]]+=m>>(7+z)&1;
   }else if(i==13){
      for(int z=0;z<2;z++)start[z][t[z]]++;
      n++;
   }else{
      int x=i>=10,y=1-x;
      g[x][t[x]]=t[y];
      if(m>>(7+y)&1)adj[x]=t[x];
      EACH(k,m&127)slot[x][k]=t[x];
      t[x]++;
   }
 }
 for(int x=0;x<2;x++)for(int j=0;j<3;j++){
    int y=1-x;bool ok=true;
    for(int k=0;k<=3;k++){
       int v=start[y][k]+(g[x][j]==k);if(v>3||(!v&&k>0&&k<3))ok=false;
    }
    if(ok)e[x][j]|=x?256:128;
    if(adj[x]==j)assert(ok);
 }
 for(int i=0;i<7;i++){
    int A=aa[i],B=bb[i],a=(slot[0][i]<A),c=(slot[1][i]<B);
    int cur=b[i]+a+c;
    assert(down9[i]<=cur&&cur<=up9[i]);
    int f=(cur-2*a+1>=down9[i]&&cur-2*a+1<=up9[i])?7:(a?(1<<A)-1:8-(1<<A));
    int h=(cur-2*c+1>=down9[i]&&cur-2*c+1<=up9[i])?7:(c?(1<<B)-1:8-(1<<B));
    if(f==7&&h==7&&a==c&&A&&B&&A<3&&B<3&&(cur-4*a+2>up9[i]||cur-4*a+2<down9[i])){
        if((A>B)==bool(a))f=a?(1<<A)-1:8-(1<<A);
        else h=c?(1<<B)-1:8-(1<<B);
    }
    EACH(k,f)e[0][k]|=1<<i;
    EACH(k,h)e[1][k]|=1<<i;
    EACH(k,f)EACH(z,h)assert(down9[i]<=b[i]+(k<A)+(z<B)&&b[i]+(k<A)+(z<B)<=up9[i]);
 }
 D left=cover0(e[0]),right=cover0(e[1]);
 assert(left[l]&&right[r]);vol+=left.count()*right.count();
 for(int i=left._Find_first();i<280;i=left._Find_next(i))rem[i]&=~right;
}
bool check9(){
 for(auto&v:rem)v.set();
 for(int i=0;i<280;i++)while(rem[i].any()){
    int j=rem[i]._Find_first();if(!find9(i,j))return false;
    clear9(i,j);
 }
 return true;
}
