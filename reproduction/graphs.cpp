#include<bits/stdc++.h>
using namespace std;
using U=uint64_t;
using P=array<int,7>;
struct G{
   int n[7],d[7],s;int m[7]; // arc out masks
};
struct Perm{P f;};
int bc(int m){return __builtin_popcount(m);}
int main(int argc,char**argv){
 long long classes[10]={},weight[10]={};
 for(int z=0;z<=7;z++)for(int u=0;u<=7-z;u++){
    int t=7-z-u,s=u+2*t;
    if(s>9)continue;
    G g={};vector<Perm>Pv;
    P f;iota(f.begin(),f.end(),0);
    for(int i=0;i<7;i++)g.n[i]=(i>=z)+(i>=z+u);
    do{
       int x=1;for(int i=0;i<7;i++)if(g.n[i]!=g.n[f[i]])x=0;
       if(!x)continue;
       Perm p={f};
       Pv.push_back(p);
    }while(next_permutation(f.begin(),f.end()));
    vector<int>hold[8];for(int i=0;i<Pv.size();i++)hold[0].push_back(i);
    auto walk=[&](auto&&walk,int k)->void{
      if(k==7){
        assert(Pv.size()%hold[7].size()==0);
        U size=5040/hold[7].size();classes[s]++;weight[s]+=size;
        cout<<s<<" "<<size;for(int x:g.m)cout<<" "<<x;cout<<"\n";
        return;
      }
      for(int m=0;m<128;m++)if(!(m>>k&1)&&bc(m)==g.n[k]){
         int b=0;
         for(int x=m;x;x&=x-1)if(g.d[__builtin_ctz(x)]>=3)b=1;
         if(b)continue;
         g.m[k]=m;hold[k+1].clear();
         for(int y:hold[k]){
             auto &p=Pv[y];int t=0;
             for(int i=0;i<=k;i++){
                if(p.f[i]>k)break;
                // compare inverse images of original to row at i
                int v=0;
                for(int a=0;a<7;a++)if(g.m[p.f[i]]>>p.f[a]&1)v|=1<<a;
                t=v-g.m[i];if(t)break;
             }
             if(t<0){b=1;break;}
             if(!t)hold[k+1].push_back(y);
         }
         if(!b){
            for(int x=m;x;x&=x-1)g.d[__builtin_ctz(x)]++;
            walk(walk,k+1);
            for(int x=m;x;x&=x-1)g.d[__builtin_ctz(x)]--;
         }
      }
    };
    walk(walk,0);
 }
 for(int s=0;s<=9;s++)cerr<<s<<" "<<classes[s]<<" "<<weight[s]<<endl;
}
