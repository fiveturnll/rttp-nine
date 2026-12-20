#include "extra.hpp"
using UL=uint64_t;
struct B{UL x[16];};
B rem[10000],mask0[3][1024];
int m0,m1,nw;
void begin0(){
 int m[3]={ns[4],ns[5],ns[6]};
 m0=ns[0]*ns[1]*ns[2]*ns[3];m1=m[0]*m[1]*m[2];nw=(m1+3)/4;
 for(int j=0;j<3;j++){
    for(int b=1;b<(1<<m[j]);b++){
      if(b&(b-1)){
         B &u=mask0[j][b],&v=mask0[j][b&(b-1)],&w=mask0[j][b&-b];
         for(int l=0;l<16;l++)u.x[l]=v.x[l]|w.x[l];
      }else{
         B &u=mask0[j][b];u={};
         for(int n=0;n<m1;n++){
           int q=n;
           for(int h=2;h>j;h--)q/=m[h];
           if(b>>(q%m[j])&1)u.x[n/64]|=1ull<<(n%64);
         }
      }
    }
 }
 for(int i=0;i<m0;i++)rem[i]=mask0[0][(1<<m[0])-1];
}
L vol=0,ops=0;
void clear0(Rect z){
 B x;
 int m=1;for(int i=0;i<7;i++)m*=bc(z.a[i]);vol+=m;largest=max(largest,m);
 for(int j=0;j<16;j++)x.x[j]=~(mask0[0][z.a[4]].x[j]&mask0[1][z.a[5]].x[j]&mask0[2][z.a[6]].x[j]);
 EACH(a,z.a[0])EACH(b,z.a[1])EACH(c,z.a[2]){
   B *p=rem+((a*ns[1]+b)*ns[2]+c)*ns[3];
   EACH(d,z.a[3]){
      ops++;
      for(int j=0;j<16;j++)p[d].x[j]&=x.x[j];
   }
 }
}

int incoming[7],elapsed[7],lastorder[7];
bool usable(){
   int sat=0;
   for(int i=0;i<7;i++){
      incoming[i]=0;
      for(int j=0;j<7;j++)if(out[j]>>i&1)incoming[i]|=1<<j;
      sat+=bc(incoming[i])==3;
   }
   int q=127,old;
   do{old=q;EACH(i,q)if(bc(out[i]&q)<2)q^=1<<i;}while(old!=q);
   return sat<=1&&!q;
}
int trial(int mask,int ticks,int k){
   if(mask==127)return true;
   EACH(v,127^mask){
      int b=bc(incoming[v]&mask);
      int h=max(max(dg[v],int(!lowh[v])),b+ticks);
      if(h+highh[v]<=3){
        elapsed[k]=h-b;lastorder[k]=v;
        if(trial(mask|1<<v,h-b,k+1))return true;
      }
   }
   return false;
}
bool syncok(){
  if(!trial(0,0,0))return false;
  int x=0,t=0,g[7]={};
  for(int k=0;k<7;k++){
    int v=lastorder[k];
    assert(!(x>>v&1)&&elapsed[k]>=t&&elapsed[k]<=3);
    x|=1<<v;t=elapsed[k];
    int p=t+g[v];assert(p+lowh[v]>=1&&p+highh[v]<=3&&3+dg[v]-p<=3&&3+dg[v]-p>=0);
    EACH(i,out[v])g[i]++;
  }
  return true;
}
long long rejects=0,passing=0;

void resolve(Rect z){
 for(int i=0;i<m0;i++)for(int j=0;j*64<m1;j++){
    while(rem[i].x[j]){
      int v=i;Rect corner;
      for(int x=3;x>=0;x--){corner.a[x]=1<<(v%ns[x]);v/=ns[x];}
      v=j*64+__builtin_ctzll(rem[i].x[j]);
      for(int x=6;x>=4;x--){corner.a[x]=1<<(v%ns[x]);v/=ns[x];}
      int run=0;
      for(;;){
      if(!solve(corner,1000000)){cerr<<"miss";abort();}
      matrix();
         Rect y=enlarge(z,0);
         if(run>=2000){y=corner;for(int u=0;u<7;u++)lowh[u]=highh[u]=have[u][2];}
         for(int i=0;i<7;i++)assert(y.a[i]&corner.a[i]);
         if(syncok()){
             passing++;
             clear0(y);break;
         }
         rejects++;
         if(++run>200000){cerr<<"failed ";for(int i=0;i<7;i++)cerr<<out[i]<<" ";cerr<<"acts ";for(int i=0;i<7;i++)cerr<<data0[i][act[i]]<<" ";cerr<<endl;exit(3);}

      }
    }
 }
}
int main(int argc,char**argv){
 int n=0,k;L a;
 while(cin>>k>>a){
    n++;for(int&x:out)cin>>x;if((n-1)%atoi(argv[1])!=atoi(argv[2]))continue; if(argc>3&&n<=atoi(argv[3]))continue;rng0=n+53516;
    if(!usable())continue;rejects=passing=0;prepare();make();begin0();
    Rect z;int m=1;for(int i=0;i<7;i++){z.a[i]=(1<<ns[i])-1;m*=ns[i];}
    largest=mx=0;found=queries=tries=ops=vol=0;
    resolve(z);assert(passing+rejects==queries);for(int j=0;j<m0;j++)for(auto part:rem[j].x)assert(!part);
    cout<<n<<" "<<k<<" "<<m<<" "<<queries<<" "<<tries<<" "<<largest<<" "<<vol/queries<<" "<<ops/queries<<" "<<a<<" "<<rejects<<" "<<passing<<endl;
 }
}
