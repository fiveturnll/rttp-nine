
#include "cut.hpp"
int c,F0,E,arr[9],lab[9],nopt[9],opts[9][10][3],tr[9][3],pats[9][3];
U M[1024],runs[10],cnt,cc,fff,alt,leaves,bad;
bool solve(int a,int b,int start,int stopi){
   int m=512|1<<a|1<<b;
   U need=M[m]*4,cap=top^(need*2);
   U seed=0;
   int d[7],n=0,pick[10]={};
   for(int i=0;i<9;i++)if(i!=a&&i!=b){
      if(i>=start&&i<stopi){pick[i]=tr[i][0];seed+=M[pick[i]];}
      else d[n++]=i;
   }
   if((seed+low*4)&cap)return false;
   auto go=[&](auto&&go,int k,U x)->bool{
      if(((x+(n-k+4)*M[m])&(need*2))!=need*2)return false;
      if(k==n){
          if((x&need)!=need)return false;
          int incoming[10]={};
          for(int i=0;i<9;i++)if(i!=a&&i!=b){
             assert(pick[i]&m);EACH(v,pick[i])incoming[v]|=1<<i;
          }
          for(int i=0;i<10;i++){
             if(m>>i&1){assert(bc(incoming[i])>=4);continue;}
             assert(bc(incoming[i])<=3);
             if(bc(incoming[i])==3)for(int j=0;j<i;j++)if(!(m>>j&1))
               if(bc(incoming[j])==3)return false;
          }
          int q=1023^m,old;
          do{old=q; EACH(i,q)if(bc(pick[i]&q)<2)q^=1<<i;}while(q!=old);
          return q==0;
      }
      auto v=tr[d[k]];
      for(int j=0;j<3;j++)if(v[j]&m){
          pick[d[k]]=v[j];U w=x+M[v[j]];
          if(!((w+4*low)&cap)&&go(go,k+1,w))return true;
      }
      return false;
   };
   return go(go,0,seed);
}
int level(int z){
  for(int j=0;j<3;j++)if(tr[8][j]&512)return tr[8][j]&255;
  return 0;
}
void walk(int dep,vector<int> var){
 runs[dep]++;
 for(int z=0;z<8;z++)if(solve(z,8,dep,c))return;

 int w=0;for(int h:var){
    memcpy(tr[8],decks[8][h],3*sizeof(int));
    bool ok=true;
    for(int a=1;a<8&&ok;a++)for(int b=0;b<a&&ok;b++)if(solve(a,b,dep,c))ok=false;
    if(ok)var[w++]=h;
 }
 alt+=var.size();var.resize(w);
 if(!w)return;
 if(dep==c){cerr<<"uncovered!"<<endl;exit(2);}
 for(int t=0;t<nopt[dep];t++){
    memcpy(tr[dep],opts[dep][t],sizeof(tr[0]));
    walk(dep+1,var);
 }
}
void load0(){
   int p=0;for(int j=0;j<8;j++){lab[j]=0;if(F0>>j&1)arr[p++]=j;if(E>>j&1)arr[p++]=j;}
   assert(p==c);
   for(int i=c;i<8;i++){
       cin>>tr[i][0]>>tr[i][1];tr[i][2]=1023^(1<<i)^tr[i][0]^tr[i][1];
       EACH(v,tr[i][0]&255)lab[v]++;
   }
   for(int i=0;i<c;i++)lab[arr[i]]++;
   do{
      int g=0;for(int i=0;i<c;i++)g+=arr[i]==i;if(g)continue;
      fff++;
      for(int i=0;i<c;i++){
          int m=768|1<<arr[i];tr[i][0]=m;nopt[i]=0;
          for(int t=0;t<280;t++)if(decks[i][t][2]==m){
             auto *u=opts[i][nopt[i]++];
             u[0]=m;u[1]=decks[i][t][0];u[2]=decks[i][t][1];
          }
          assert(nopt[i]==10);
      }
      vector<int>var;
      for(int h=0;h<280;h++){
           memcpy(tr[8],decks[8][h],3*sizeof(int));int m=level(8);
           bool ok=true;EACH(v,m)if(lab[v]>=c)ok=false;
           if(ok)var.push_back(h);
      }
      walk(0,var);
   }while(next_permutation(arr,arr+c));
}
int main(){
 init();for(int j=0;j<1024;j++)M[j]=rep(j);
 while(cin>>c>>F0>>E){cc++;load0();}
 cout<<"verified "<<cc<<" mappings "<<fff<<" levels ";for(auto k:runs)cout<<k<<" ";cout<<" leaves "<<leaves<<" alternatives "<<alt<<endl;
 return 0;
}

