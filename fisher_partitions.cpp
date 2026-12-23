#include <array>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <numeric>
#include <algorithm>
using namespace std; using zt=long long;
constexpr int N=65536,U=720720; constexpr zt NEG=-1000000000000LL;
int canon[N],pc[N];zt g[N],A[9][N],B[4][9][N];unsigned long long trials=0;
int main(){
 const int masks[]={1,7,9,10,11,14},weights[]={3,2,2,1,2,2};
 for(int m=1;m<N;m++){pc[m]=__builtin_popcount((unsigned)m);canon[m]=m;
  for(int t=1;t<16;t++){int r=0;for(int z=m;z;z&=z-1)r|=1<<(__builtin_ctz(z)^t);canon[m]=min(canon[m],r);}
  for(int j=0;j<6;j++){int v=0;for(int z=m;z;z&=z-1)v+=__builtin_parity(__builtin_ctz(z)&masks[j])?-1:1;g[m]+=zt(weights[j])*v*v*(U/pc[m]);} 
 }
 for(int j=0;j<=8;j++)for(int m=0;m<N;m++){A[j][m]=NEG;for(int h=0;h<4;h++)B[h][j][m]=NEG;}
 for(int cnt=1;cnt<=16;cnt++)for(int m=1;m<N;m++)if(canon[m]==m&&pc[m]==cnt){
  A[1][m]=g[m]; int rest=m^(m&-m);
  for(int v=rest;v;v=(v-1)&rest){int a=m^v,bb=canon[v];for(int j=2;j<=min(8,pc[v]+1);j++){A[j][m]=max(A[j][m],g[a]+A[j-1][bb]);trials++;}}
  for(int j=1;j<=min(8,cnt);j++)B[1][j][m]=g[m]+A[j][m];
  // Child holding least-numbered element is distinguished; other children are previously optimized.
  for(int v=rest;v;v=(v-1)&rest){int a=m^v,aa=canon[a],bb=canon[v];
   for(int h=2;h<=min(3,pc[v]+1);h++)for(int f=1;f<=min(8,pc[a]);f++)
    for(int q=h-1;q<=min(8-f,pc[v]);q++){B[h][f+q][m]=max(B[h][f+q][m],g[a]+A[f][aa]+B[h-1][q][bb]);trials++;}}
 }
 zt best=NEG;int root=0,hbest=0,jbest=0;
 for(int a=2;a<N-1;a+=2){int b=65535^a;for(int h=1;h<=3;h++)for(int j=h;j<=8-(4-h);j++){
  if(4-h>pc[b]||8-j>pc[b]||h>pc[a]||j>pc[a])continue;
  zt v=g[a]+g[b]+B[h][j][canon[a]]+B[4-h][8-j][canon[b]];
  if(v>best){best=v;root=a;hbest=h;jbest=j;}
 }}
 auto f=gcd(best,zt(16)*U);printf("unrestricted nested optimal sum=%lld/%lld; representative transitions=%llu; root=%04x + %04x, allocations (%d,%d),(%d,%d)\n",best/f,16LL*U/f,trials,root,65535^root,hbest,jbest,4-hbest,8-jbest);
}
