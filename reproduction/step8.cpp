#include "engine.hpp"
using Set=bitset<175>;
Set admit[3][128];
void build(){
 cases();
 for(int i=0;i<np;i++)for(int j=0;j<3;j++)for(int m=0;m<128;m++)
    if(!(parts[i][j]&~m))admit[j][m].set(i);
}
Set replay(){
 int r[7]={},turn=0,clock0=0,seen=0;
 int mask[3]={},ph=7-bc(W);
 for(int k=0;k<12;k++){
   int i=sol[k];
   if(i==10){ph++;clock0++;}
   if(i>=7&&i<10){assert(!turn||ph);ph=0;turn++;}
   if(i<7){
      assert(!(seen>>i&1));int v=r[i]+clock0;
      for(int a=0;a<3;a++){int y=v+(a<turn);if(lo[i]<=y&&y<=hi[i])mask[a]|=1<<i;}
      ph+=W>>i&1;seen|=1<<i;EACH(z,out[i])++r[z];
   }
   assert(ph<=3);
 }
 assert(seen==127&&turn==3&&clock0==2);
 Set hit;
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)if(j!=i)hit|=admit[0][mask[i]]&admit[1][mask[j]]&admit[2][mask[3-i-j]];
 return hit;
}
long long tries0=0;
bool covers(int w){
 W=w;done++;
 Set left;left.set();
 while(left.any()){
    int k=left._Find_first();
    if(!test(k))return false;
    Set h=replay();assert(h[k]);left&=~h;
 }
 return true;
}
int deg[128],dx[128],dy[128],cnt0[128],asks[5000][2],nq;
void start0(){
 memset(deg,0,sizeof deg);nq=0;
 for(int i=0;i<nW;i++)for(int j=i;j<nW;j++)if(viableW(okW[i],okW[j])){
    int a=okW[i],b=okW[j];asks[nq][0]=a;asks[nq++][1]=b;deg[a]++;deg[b]++;
 }
 assert(nq);
 for(int i=0;i<nq;i++)if(deg[asks[i][0]]<deg[asks[i][1]])swap(asks[i][0],asks[i][1]);
}
struct Check{int r;vector<int>bad;};
vector<int> saved[128],dead[128];
bool certify(int m){
 tries0++;
 for(int i=0;i<7;i++){lo[i]=max(1,dg[i]);hi[i]=1+(m>>i&1)+(m>>(7+i)&1);}
 if(reqA==127)lo[0]=hi[0]=0;
 int res[128]={};
 auto chk=[&](int w){
   if(res[w])return res[w]>0;
   for(int z:saved[w])if((z&m)==z){res[w]=1;return true;}
   for(int z:dead[w])if((z&m)==m){res[w]=-1;return false;}
   bool ok=covers(w);if(ok)saved[w].push_back(m);else dead[w].push_back(m);res[w]=ok?1:-1;return ok;
 };
 for(int i=0;i<nq;i++)if(!chk(asks[i][0])&&!chk(asks[i][1]))return false;
 return true;
}
int main(int argc,char**argv){
 int n=0,s,w;build();
 while(cin>>s>>w){
   n++;for(int&i:out)cin>>i;if((n-1)%atoi(argv[1])!=atoi(argv[2])||!init())continue;
   minimal();start0();for(int i=0;i<128;i++){saved[i].clear();dead[i].clear();}
   vector<int> poss,bad;done=calls=nodes=tries0=0;
   auto dom=[&](int m){for(int x:poss)if((x&m)==x)return true;return false;};
   auto process=[&](int m){if(dom(m))return true;
       if(certify(m)){poss.push_back(m);return true;}
       return false;
   };
   for(int m:mins)if(!process(m))bad.push_back(m);
   set<int> pending;
   for(int m:bad)for(int i=0;i<7;i++)if(!(m>>(7+i)&1))pending.insert(m|(1<<(i+((m>>i&1)?7:0))));
   int depth=0;
   while(!pending.empty()&&depth<2){
     set<int> nxt;
     for(int m:pending)if(!process(m)){
        for(int i=0;i<7;i++)if(!(m>>(7+i)&1))nxt.insert(m|(1<<(i+((m>>i&1)?7:0))));
     }
     pending.swap(nxt);depth++;
     if(!poss.empty())break;
   }
   cout<<n<<" "<<mins.size()<<" "<<bad.size()<<" "<<nq<<" "<<tries0<<" "<<done<<" "<<calls<<" "<<nodes<<" "<<poss.size();
   for(int x:poss)cout<<" "<<x;
   cout<<endl;
 }
}
