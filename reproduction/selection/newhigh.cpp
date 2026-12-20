#define main oldMain
#include "newpost.cpp"
#undef main
set<vector<int>> types;
long long extra=0,probes[10];
void test(int d){
  probes[d]++;
  if(d>=c-5)for(int z=0;z<8;z++)if(solve(z,8,d,c))return;
  if(d==c){
     extra++;
     if(extra<=2){cerr<<"failure ";for(int i=0;i<8;i++)for(int b:tr[i])cerr<<b<<" ";cerr<<endl;}
     vector<int>var(280);iota(var.begin(),var.end(),0);walk(d,var);
     return;
  }
  for(int a=0;a<10;a++){
      memcpy(tr[d],opts[d][a],3*sizeof(int));
      test(d+1);
  }
}
void away(int j){
 if(j==8){cc++;test(0);return;}
 int count=0;
 for(int g=0;g<280;g++){
    auto *v=decks[j][g];if((v[2]&768)==768)continue;
    memcpy(tr[j],v,3*sizeof(int));count++;away(j+1);
 }
 assert(count==210);
}
void nexttype(){
 vector<int> cycles,chains;int used=0;
 int pr[8];fill_n(pr,8,-1);
 for(int i=0;i<c;i++)pr[arr[i]]=i;
 for(int j=c;j<8;j++){
   int s=0;
   for(int u=pr[j];u>=0;u=pr[u]){s++;used|=1<<u;}
   chains.push_back(s);
 }
 for(int i=0;i<c;i++)if(!(used>>i&1)){
   int u=i,s=0;do{used|=1<<u;s++;u=arr[u];}while(u!=i);
   cycles.push_back(s);
 }
 sort(cycles.begin(),cycles.end());sort(chains.begin(),chains.end());
 cycles.push_back(-1);cycles.insert(cycles.end(),chains.begin(),chains.end());
 if(!types.insert(cycles).second)return;
 for(int i=0;i<c;i++){
   int m=768|1<<arr[i];tr[i][0]=m;nopt[i]=0;
   for(int t=0;t<280;t++)if(decks[i][t][2]==m){
       int *u=opts[i][nopt[i]++];
       u[0]=m;u[1]=decks[i][t][0];u[2]=decks[i][t][1];
   }
   assert(nopt[i]==10);
 }
 away(c);
}
int main(int argc,char**argv){
 c=atoi(argv[1]);init();for(int j=0;j<1024;j++)M[j]=rep(j);
 iota(arr,arr+8,0);
 do{
   bool ok=true;
   for(int j=0;j<c;j++)if(arr[j]==j)ok=false;
   if(ok)nexttype();
 }while(next_permutation(arr,arr+8));
 cout<<"D "<<c<<" classes "<<types.size()<<" profiles "<<cc<<" probes ";for(auto x:probes)cout<<x<<" ";cout<<" extra "<<extra<<endl;
}
