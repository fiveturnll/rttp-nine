#include "bulk.hpp"
int main(int argc,char**argv){
  pre();int n=0,k,w;ifstream f(argc>3?argv[3]:"lib");vector<int>prof;
  int nc=0;
  while(cin>>k>>w){
    n++;for(int&i:out)cin>>i;if(!init())continue;readlib0(n,f,prof);
    if(argc==3&&out[1]==0)continue;
    if(nc++%atoi(argv[1])!=atoi(argv[2])||prof.empty())continue;
    if(reqA==127)prof={0};
    vector<int> us;for(int i=0;i<nW;i++)for(int j=i;j<nW;j++)if(viableW(okW[i],okW[j]))us.push_back(128*okW[i]+okW[j]);
    long long basecalls=solves9,old=blocks;
    vector<int>pass=prof;
    for(int h=0;h<us.size()&&pass.size();h+=64){
        initblock(us,h);
        vector<int>next;
        for(int m:pass)if(checkblock(m))next.push_back(m);
        pass.swap(next);
    }
    cout<<n<<" "<<prof.size()<<" "<<us.size()<<" "<<blocks-old<<" "<<solves9-basecalls<<" "<<pass.size();for(int m:pass)cout<<" "<<m;cout<<endl;
  }
}
