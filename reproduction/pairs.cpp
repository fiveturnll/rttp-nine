#include "rectangles.hpp"
int main(int argc,char**argv){
  pre();int n=0,k,w;ifstream f(argc>3?argv[3]:"lib");vector<int>prof;
  int nf=0,nall=0,nw=0,nng=0,nc=0;
  while(cin>>k>>w){
    n++;for(int&i:out)cin>>i;if(!init())continue;readlib0(n,f,prof);
    if((argc==3&&out[1]!=0)||nc++%atoi(argv[1])!=atoi(argv[2]))continue;
    if(prof.empty())continue;
    if(reqA==127)prof={0};
    vector<int> us;for(int i=0;i<nW;i++)for(int j=i;j<nW;j++)if(viableW(okW[i],okW[j]))us.push_back(128*okW[i]+okW[j]);
    vector<vector<int>> safe(us.size()),rej(us.size());
    long long basecalls=solves9;
    int tested=0;vector<int>pass;
    for(int m:prof){
       int nbad=0;
       for(int i=0;i<us.size();i++){
          int a=us[i]/128,b=us[i]%128;
          bool ok=false;for(int z:safe[i])if((z&m)==z)ok=true;
          if(ok)continue;
          for(int z:rej[i])if((z&m)==m)nbad=1;
          if(nbad)break;
          init9(a,b,m);
          if(idx9>1000000000){memset(seen9,0,sizeof seen9);idx9=0;}
          tested++;
          if(!check9()){
             nbad=1;rej[i].push_back(m);
             cerr<<n<<" "<<m<<" "<<a<<" "<<b<<endl;break;
          }
          safe[i].push_back(m);
       }
       if(!nbad)pass.push_back(m);
    }
    cout<<n<<" "<<prof.size()<<" "<<us.size()<<" "<<tested<<" "<<solves9-basecalls<<" "<<pass.size();for(int m:pass)cout<<" "<<m;cout<<endl;
  }
}
