
#include "cut.hpp"
using B=bitset<210>;
int C,F,dup0,idx[8],mg[8][210][3],hh[8][210][8],fc;
U V[8][210][3],mask[1024];
B allowed[8][256];
long long hist[10],acc,repn,sc,tm0;
struct Perm{int p[8],t[8][210];};
vector<Perm> G;
vector<int> holders[9];
int num[8][256][256];
void setup(){
 init();for(int i=0;i<1024;i++)mask[i]=rep(i);
 for(int i=C;i<8;i++){
    int l=0;
    for(int j=0;j<280;j++){
       int x=0,y=0;
       for(int a=0;a<3;a++){
           int m=decks[i][j][a];
           if(m&512)x=m;if(m&256)y=m;
       }
       if(x==y)continue;
       int *d=mg[i][l];d[0]=x;d[1]=y;d[2]=1023^x^y^(1<<i);
       num[i][x&255][y&255]=l;
       for(int a=0;a<3;a++){
          V[i][l][a]=mask[d[a]];EACH(z,d[a]&255)hh[i][l][z]=a;
       }
       l++;
    }
    assert(l==210);
    for(int m=0;m<256;m++)for(int k=0;k<210;k++)if(!(mg[i][k][0]&m))allowed[i][m].set(k);
 }
 // vertices 0..C-1 fixed row group; remaining N. first fc fixed and first C-fc N are helper targets
 array<int,8> p;iota(p.begin(),p.end(),0);
 do{
    bool ok=true;for(int i=0;i<8;i++)if((i<C)!=(p[i]<C)||((F>>i^F>>p[i])&1)||((dup0>>i^dup0>>p[i])&1))ok=false;
    if(!ok)continue;
    Perm h={};
    auto act=[&](int m){int x=0;EACH(i,m&255)x|=1<<p[i];return x;};
    for(int i=0;i<8;i++){
       h.p[p[i]]=i;
       if(i>=C)for(int a=0;a<210;a++)h.t[i][a]=num[p[i]][act(mg[i][a][0])][act(mg[i][a][1])];
    }
    holders[C].push_back(G.size());G.push_back(h);
 }while(next_permutation(p.begin(),p.end()));
}
constexpr U O=0x11111111,T=O*8;
int tobyte(U h){int m=0;for(;h;h&=h-1)m|=1<<(__builtin_ctzll(h)/4);return m;}
B co[10][10][256];int last=7;
void prec(){
 for(int z=0;z<8;z++)for(int d=0;d<8;d++){
    int l=0;if(d&1)l|=512;if(d&2)l|=256;if(d&4)l|=1<<z;
    for(int n=0;n<210;n++)for(auto u:mg[last][n])if((u&l)==l&&(u&(768|1<<z)))for(int t=255&~u;;t=(t-1)&~u){
        co[z][d][t].set(n);if(!t)break;
    }
 }
}
U heavy(int z){return ((O^(mask[1<<z]))*8);}
U base(int z){
 return (mask[F]+mask[dup0])+mask[768]*(C-(z<C));
}
int gl[8],picked[8];
bool checkZ(int z,B &left){
   U bad=heavy(z);
   int n=0;for(int i=C;i<7;i++)if(i!=z)gl[n++]=i;
   U start=base(z); // pessimistic extra mark if z is in P
   int lastactive=(z!=7);
   auto loop=[&](auto&& loop,int j,U s)->bool{
     int nx=4-int(s>>36),ny=4-int(s>>32&15),nz=4-int(s>>(4*z)&15);
     int r=n-j+lastactive;
     if(max(0,nx)+max(0,ny)>r||nz>r)return false;
     if(j==n){
        U sat=(s+5*O)&bad;
        if(sat&(sat-1))return false; // certify at most one saturated vertex in this pass
        // Remove any known N vertex that has fewer than two destinations left.
        // Row 7 can be arbitrary here.
        int possible=(255 & ~((1<<C)-1))&~(1<<z);
        int prev;
        do{
           prev=possible;
           EACH(i,possible&127)if(bc(picked[i]&possible)<2)possible^=1<<i;
        }while(prev!=possible);
        if(bc(possible)>=3)return false;
        if(!lastactive)return true;
        int l=(nx>0)+2*(ny>0)+4*(nz>0);
        U two=(s+6*O)&bad;
        int forb=tobyte(two);
        if(sat)left&=~co[z][l][forb];
        else if(two&(two-1)){
            EACH(v,forb)left&=~co[z][l][forb^(1<<v)];
        }else left&=~co[z][l][0];
        return left.none();
     }
     int i=gl[j],k=idx[i],w=hh[i][k][z];
     for(int b=0;b<3;b++){
        int a=(w+b)%3;if((a==2||nz==r)&&a!=w)continue;
        U u=s+V[i][k][a];if((u+4*O)&bad)continue;
        picked[i]=mg[i][k][a];if(loop(loop,j+1,u))return true;
     }
     return false;
   };
   return loop(loop,0,start);
}
int det,off;
bool rec(int i,U h){
  hist[i]++;
  if(i==7){
     B left=allowed[7][tobyte((h+(8-C)*O)&T)];
     if(left.none())return false;
     for(int z=7;z>=C;z--)if(checkZ(z,left))return false;
     sc++;
     for(int z=0;z<C;z++)if(checkZ(z,left))return false;
     for(int a=left._Find_first();a<210;a=left._Find_next(a)){
        idx[7]=a;
        acc++;
        {cout<<C<<" "<<F<<" "<<dup0;for(int j=C;j<8;j++)cout<<" "<<mg[j][idx[j]][0]<<" "<<mg[j][idx[j]][1];cout<<endl;}
     }
     return false;
  }
  for(int a=0;a<210;a++){
    idx[i]=a;U x=h+V[i][a][0];
    if((x+(7-C)*O)&T)continue;
    bool b=true;holders[i+1].clear();
    for(int y:holders[i]){
       auto &p=G[y];int ord=0;
       for(int j=C;j<=i&&p.p[j]<=i;j++){
           ord=p.t[p.p[j]][idx[p.p[j]]]-idx[j];
           if(ord)break;
       }
       if(ord<0){b=false;break;}
       if(!ord)holders[i+1].push_back(y);
    }
    if(!b)continue;
    if(i==C+1&&(tm0++)%det!=off)continue;
    rec(i+1,x);
  }
  return false;
}
int main(int argc,char**argv){
 C=atoi(argv[1]);fc=atoi(argv[2]);if(argc==5)F=(1<<fc)-1|((1<<(C-fc))-1)<<C;
 dup0=0;if(argc>5){dup0=atoi(argv[5]);F=fc;}
 det=atoi(argv[3]);off=atoi(argv[4]);setup();prec();rec(C,(mask[F]+mask[dup0]));
 cout<<"C "<<C<<" "<<fc<<" counts ";for(auto t:hist)cout<<t<<" ";cout<<" candidates "<<sc<<" rem "<<acc<<" time "<<0<<endl;
}

