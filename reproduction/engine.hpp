
#include "minimal.hpp"
int W,arr[7],lo[7],hi[7],sol[13],mark[4096][4],iter;
int parts[180][3],np;
long long nodes=0,calls=0,done=0;
bool ok8(int left,int A,int depth){
 if(!left)return true;
 if(mark[left][A]==iter)return false;mark[left][A]=iter;nodes++;
 int st=127^(left&127),t=(left>>7)&7,y=2-bc(left>>10);
 int m=left;
 EACH(i,left&127){
    int k=edge[st][i]+!(arr[i]&t)+y;
    if(k>hi[i])return false;
    if(k<lo[i])m&=~(1<<i);
 }
 if(t!=7&&!A)m&=~896;
 if(A==3)m&=~3072;
 EACH(i,m&2047){
    int a=i>=7&&i<10?0:A+(i==10?1:(W>>i&1));
    if(a>3)continue;
    sol[depth]=i;
    if(ok8(left^(1<<(i==10&&(left&2048)?11:i)),a,depth+1))return true;
 }
 return false;
}
bool test(int a){
 for(int b=0;b<3;b++){EACH(z,parts[a][b])arr[z]=1<<b;}
 iter++;calls++;
 return ok8(4095,7-bc(W),0);
}
void cases(){
 for(int a=1;a<128;a++)for(int b=a+1;b<128;b++){
    int c=127^a^b;
    if(!(a&b)&&b<c&&max({bc(a),bc(b),bc(c)})<=3){
       parts[np][0]=a;parts[np][1]=b;parts[np][2]=c;np++;
    }
 }
 assert(np==175);
}
