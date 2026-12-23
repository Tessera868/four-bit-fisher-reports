#include <array>
#include <vector>
#include <cstdio>
#include <cstdint>
#include <numeric>
#include <algorithm>
#include <set>
#include <tuple>
using namespace std;
constexpr int N=1<<16;constexpr int U=720720; // lcm(1..16); score scaled by 16*U.
int pa[3][N];int64_t dp[3][N],g[N];
void tree(int mask,int t,int depth){
 if(!t||!mask)return;
 int a=pa[t-1][mask],b=mask^a;
 printf("depth %d: %04x -> %04x + %04x; children cost %lld\n",depth,mask,a,b,(long long)(g[a]+g[b]));
 tree(a,t-1,depth+1);tree(b,t-1,depth+1);
}
long long ways(int mask,int h){
 static long long memo[4][N]{}; if(h==0||!mask)return 1;if(memo[h][mask])return memo[h][mask];
 int rest=mask^(mask&-mask);long long z=0;for(int a=rest;;a=(a-1)&rest){int b=mask^a;
 int64_t score=g[a]+g[b]+(h>1?dp[h-2][a]+dp[h-2][b]:0);
 if(score==dp[h-1][mask])z+=ways(a,h-1)*ways(b,h-1);if(!a)break;}
 return memo[h][mask]=z;
}
std::array<long long,5> byimbal(int m,int h){
 static std::array<long long,5> memo[4][N]{};static bool seen[4][N]{};
 std::array<long long,5> out{};if(!m||!h){out[0]=1;return out;}
 if(seen[h][m])return memo[h][m];
 int rest=m^(m&-m);for(int a=rest;;a=(a-1)&rest){int b=m^a;
  int64_t sc=g[a]+g[b]+(h>1?dp[h-2][a]+dp[h-2][b]:0);
  if(sc==dp[h-1][m]){auto l=byimbal(a,h-1),r=byimbal(b,h-1);int t=(h==1&&__builtin_popcount((unsigned)a)!=__builtin_popcount((unsigned)b));
   for(int i=0;i<5;i++)for(int j=0;i+j+t<5;j++)out[i+j+t]+=l[i]*r[j];}
  if(!a)break;}
 seen[h][m]=true;return memo[h][m]=out;
}
void shapes(){
 std::set<int> nodes{N-1};
 for(int h=3;h>0;h--){
  std::set<int> next;std::set<std::tuple<int,int,int>> profiles;
  size_t edges=0;
  for(auto m:nodes){if(!m)continue;int rest=m^(m&-m);
   for(int a=rest;;a=(a-1)&rest){int b=m^a;
    int64_t score=g[a]+g[b]+(h>1?dp[h-2][a]+dp[h-2][b]:0);
    if(score==dp[h-1][m]){edges++;next.insert(a);next.insert(b);
     int i=__builtin_popcount((unsigned)a),j=__builtin_popcount((unsigned)b);profiles.insert({i+j,min(i,j),max(i,j)});}
    if(!a)break;
   }
  }
  printf("optimal depth %d: %zu distinct cells; %zu distinct optimal splits; shape",4-h,nodes.size(),edges);
  for(auto [p,i,j]:profiles)printf(" %d=(%d,%d)",p,i,j);puts("");nodes=next;
 }
 auto freqs=byimbal(N-1,3);printf("optimal trees by count of unbalanced last splits:");for(auto f:freqs)printf(" %lld",f);puts("");
 printf("number of unordered optimal complete 3-stage trees: %lld\n",ways(N-1,3));
}
int main(){int labels[]={1,7,9,10,11,14},w[]={3,2,2,1,2,2};
 for(int m=1;m<N;m++){int k=__builtin_popcount((unsigned)m);
  for(int i=0;i<6;i++){int s=0;for(int j=0;j<16;j++)if((m>>j)&1)s+=__builtin_parity(labels[i]&j)?-1:1;
   g[m]+=(int64_t)w[i]*s*s*(U/k);}
 }
 int64_t ntest=0;
 for(int h=0;h<3;h++){for(int m=1;m<N;m++){
   if(h==2 && m!=N-1)continue;
   int pivot=m&-m,other=m^pivot;int64_t best=-1;int opt=0;
   for(int a=other;;a=(a-1)&other){int b=m^a;
    int64_t score=g[a]+g[b]+(h?dp[h-1][a]+dp[h-1][b]:0);ntest++;
    if(score>best){best=score;opt=a;}if(!a)break;
   }
   dp[h][m]=best;pa[h][m]=opt;
  }
  printf("prefix through depth %d optimum sum = %lld/%d\n",h+1,(long long)dp[h][N-1],16*U);
 }
 int64_t bysize[9]={};
 for(int a=2;a<N-1;a+=2){int b=(N-1)^a,pa=__builtin_popcount((unsigned)a);int sz=min(pa,16-pa);
  bysize[sz]=max(bysize[sz],g[a]+g[b]+dp[1][a]+dp[1][b]);}
 for(int sz=1;sz<=8;sz++){auto dd=gcd(bysize[sz],int64_t(16)*U);printf("binary only, root %d:%d: %lld/%lld\n",sz,16-sz,(long long)(bysize[sz]/dd),(long long)(16*U/dd));}
 int64_t k=gcd(dp[2][N-1],(int64_t)16*U);
 printf("optimum unbalanced sum=%lld/%lld; unordered partitions considered=%lld\n",(long long)(dp[2][N-1]/k),(long long)(16*U/k),(long long)ntest);tree(N-1,3,0);shapes();}
