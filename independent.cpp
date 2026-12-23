// Independent unquotiented DP; this version derives per-cell scores directly from the paper's two-point table.
// No character sums, no translation reduction. The unbalanced model has no requirement of exact final identification.
#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <numeric>
#include <cstdlib>
#include <vector>
using namespace std;
using Z=int64_t;
constexpr int N=65536,DD=16*720720;
constexpr Z NEG=-1000000000LL*DD;
Z score[N], et[9][N], forest[4][9][N]; int pc[N];
unsigned long long evaluated=0;
void update(Z &x,Z y){if(y>x)x=y;}
vector<int> mid,leaf;
void leaves(int c,int l){
 if(l==1){leaf.push_back(c);return;}int free=c^(1<<(31-__builtin_clz((unsigned)c)));
 for(int x=free;x;x=(x-1)&free)if(et[l][c]==et[l-1][x]+score[c^x]){leaf.push_back(c^x);leaves(x,l-1);return;}
 abort();
}
void rebuild(int c,int h,int l){
 if(h==1){mid.push_back(c);leaves(c,l);return;}
 int free=c^(1<<(31-__builtin_clz((unsigned)c)));
 for(int x=free;x;x=(x-1)&free){int y=c^x;
  for(int p=h-1;p<l;p++)if(p<=pc[x]&&l-p<=pc[y]&&forest[h][l][c]==forest[h-1][p][x]+score[y]+et[l-p][y]){
   rebuild(x,h-1,p);mid.push_back(y);leaves(y,l-p);return;}}
 abort();
}
void row(const char *name,const vector<int>&v){Z s=0;printf("%s",name);for(auto x:v){s+=score[x];printf(" %04x",x);}Z den=gcd(s,(Z)DD);printf("; trace=%lld/%lld\n",(long long)(s/den),(long long)(DD/den));}
int main(){
 const int halfkern[16]={12,3,5,4,8,3,9,4,5,4,8,7,5,8,8,3};
 int kern[16]={12};
 for(int i=1;i<16;i++)kern[i]=2*halfkern[i]-12;
 for(int c=1;c<N;c++){pc[c]=pc[c>>1]+(c&1); long long pairs=0;
  for(int i=0;i<16;i++)if(c&(1<<i))for(int j=0;j<16;j++)if(c&(1<<j))pairs+=kern[i^j];
  score[c]=pairs*(720720/pc[c]);
 }
 for(int n=0;n<=8;n++)for(int c=0;c<N;c++){et[n][c]=NEG;for(int b=0;b<=3;b++)forest[b][n][c]=NEG;}
 // et[t][c]: t final report labels split from cell c.  Label the cell
 // containing the *greatest* element last, so every partition is generated.
 for(int c=1;c<N;c++){int hp=1<<(31-__builtin_clz((unsigned)c));int free=c^hp;
  et[1][c]=score[c];
  for(int a=free;a;a=(a-1)&free){int b=c^a;
   for(int labels=2;labels<=min(8,pc[a]+1);labels++){update(et[labels][c],et[labels-1][a]+score[b]);evaluated++;}} }
 for(int c=1;c<N;c++)for(int k=1;k<=min(8,pc[c]);k++)forest[1][k][c]=score[c]+et[k][c];
 for(int groups=2;groups<=3;groups++)for(int c=1;c<N;c++){int hp=1<<(31-__builtin_clz((unsigned)c));int free=c^hp;
  for(int a=free;a;a=(a-1)&free){
   if(pc[a]<groups-1)continue;int b=c^a;
   for(int left=groups-1;left<=min(pc[a],7);left++){Z x=forest[groups-1][left][a]+score[b];
    for(int right=1;right<=min(8-left,pc[b]);right++){update(forest[groups][left+right][c],x+et[right][b]);evaluated++;}}
  }}
 int last=N-1;
 for(int labels:{2,4,8}){Z d=gcd(et[labels][last],(Z)DD);printf("independent optimum with %d report labels: %lld/%lld\n",labels,(long long)(et[labels][last]/d),(long long)(DD/d));}

 Z best=0,bys[9]={}; int ra=0,rh=0,rf=0;
 for(int a=1;a<(N>>1);a++){int b=last^a;
  for(int ka=1;ka<=3;ka++) for(int la=ka;la<=8-(4-ka);la++){
   int kb=4-ka,lb=8-la;if(la>pc[a]||lb>pc[b])continue;
   Z z=score[a]+score[b]+forest[ka][la][a]+forest[kb][lb][b];evaluated++;
   update(bys[min(pc[a],pc[b])],z);if(z>best){best=z;ra=a;rh=ka;rf=la;}
  }}
 for(int sz=1;sz<=8;sz++){Z d=gcd(bys[sz],(Z)DD);printf("root sizes %d, %d: %lld/%lld\n",sz,16-sz,(long long)(bys[sz]/d),(long long)(DD/d));}
 printf("unquotiented evaluated %llu candidates; best %lld/%d, first node=%04x, n2=%d,n3=%d\n",evaluated,(long long)best,DD,ra,rh,rf);rebuild(ra,rh,rf);rebuild(last^ra,4-rh,8-rf);row("coarse",{ra,last^ra});row("middle",mid);row("fine",leaf);return best==17LL*DD?0:1;
}
