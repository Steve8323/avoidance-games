/* Enumerate all subsets of the 24 isomorphism classes of 7-edge graphs
   on K6 as candidate SAFE classes. All other 7-edge subgraphs lose.
   States store two disjoint masks. Degree-pair sorting determines vertex
   order up to ties; enumerate every tied permutation before memoizing.
   The edge index is lexicographic, starting with bit 0 for (0,1).
   Unlike the small boards, a separate subgraph closure is unnecessary
   here because all losing lines have exactly seven edges.
*/
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
enum{N=6,E=N*(N-1)/2, NCAP=13000, HS=32768, MID=7};
typedef unsigned long long U;
typedef unsigned int M;
static int edge[N][N],uu[E],vv[E],size[MID+1],len;
static M mask[N],rep[MID+1][60];
typedef struct { M a,b; int move[E],d,ch; } State;
State state[NCAP];
static int cache[HS],typ[1<<E],layers[2*MID+1];
typedef struct { int d[N],src[N]; M a,b; U min; } Canon;
static void perm(Canon*c,int i,M a,M b){
 if(i==N){U code=((U)a<<E)|b;if(code<c->min)c->min=code;return;}
 for(int j=i;j<N&&c->d[j]==c->d[i];j++){
  int v=c->src[j], tmp=c->src[i]; c->src[i]=v;c->src[j]=tmp;
  M x=a,y=b;
  for(int k=0;k<i;k++){
   M old=edge[v][c->src[k]];
   if(c->a&old)x|=edge[i][k];
   if(c->b&old)y|=edge[i][k];
  }
  perm(c,i+1,x,y);
  c->src[i]=tmp;c->src[j]=v;
 }
}
U canonical(M a,M b){
 Canon c={.a=a,.b=b,.min=~0ULL};
 for(int v=0;v<N;v++){
   int q=__builtin_popcount(a&mask[v])*N+__builtin_popcount(b&mask[v]),j=v;
   while(j && q<c.d[j-1]){c.src[j]=c.src[j-1];c.d[j]=c.d[j-1];j--;}
   c.src[j]=v;c.d[j]=q;
 }
 perm(&c,0,0,0);
 return c.min;
}
static int type(M a){
 int z=__builtin_popcount(a);
 if(typ[a])return typ[a]-1;
 M u=canonical(a,0)>>E;
 if(!typ[u]){
   assert(size[z]<60);
   rep[z][size[z]]=u;
   typ[u]=++size[z];
 }
 return (typ[a]=typ[u])-1;
}
static int visit(M a,M b,int p){
 U k=canonical(a,b);a=k>>E;b=k&((1u<<E)-1);
 int h=(k*11400714819323198485ULL)>>(64-15);
 while(cache[h]){
  int i=cache[h];
  if(state[i].a==a&&state[i].b==b)return i;
  h=(h+1)%HS;
 }
 int i=cache[h]=++len;assert(len<NCAP);layers[p]++;
 State* x=&state[i];
 x->a=a;x->b=b;
 x->ch=type(p&1?a:b);
 if(p<2*MID)for(M m=(1u<<E)-1-a-b;m;m&=m-1){
  M e=m&-m;
  int k=visit((p&1)?a:a|e,(p&1)?b|e:b,p+1),j=0;
  while(j<x->d&&x->move[j]!=k)j++;
  if(j==x->d)x->move[x->d++]=k;
 }
 return i;
}
static void build(void){
 for(int i=0,k=0;i<N;i++)for(int j=i+1;j<N;j++,k++){
  mask[i]|=edge[i][j]=edge[j][i]=1u<<k;
  mask[j]|=edge[i][j];uu[k]=i;vv[k]=j;
 }
 visit(0,0,0);
#ifndef QUIET_SUMMARY
 printf("nodes %d, layer",len);
 for(int i=0;i<=2*MID;i++)printf(" %d",layers[i]);
 printf(", types");
 for(int i=0;i<=MID;i++)printf(" %d",size[i]);
 printf("\n");fflush(stdout);
#endif
}
enum{W=32};
static U dp[NCAP][W];

static U base[6];
static int byply[MID*2+1][NCAP],nply[MID*2+1];
/* A packed bit means First can force a win for this assignment.
   After the 13th edge, First must be safe and each last Second move
   must fail. Earlier layers OR First choices and AND Second choices. */
static void scan(int k){
 for(int v=0;v<6;v++)for(int j=0;j<64;j++)if(j&(1<<v))base[v]|=1ULL<<j;
 memset(nply,0,sizeof nply);
 for(int i=1;i<=len;i++){
  State q=state[i]; int g=__builtin_popcount(q.a|q.b);
  if(g<2*k)byply[g][nply[g]++]=i;
 }
 int vars=size[k];
 assert(vars>=11);
 assert(vars<=24);
 long long count=0; int first=-1,minimum=99,best=0,max=0,high=0,bydegree=-1;
 for(int block=0;block<(1<<vars);block+=64*W){
  U good[24][W];
  for(int j=0;j<vars;j++)for(int w=0;w<W;w++)
    good[j][w]=j<6?base[j]:(block+64*w)&(1<<j)?~0ULL:0ULL;
  for(int g=2*k-1;g>=0;g--){
   for(int a=0;a<nply[g];a++){
    int i=byply[g][a]; State*x=&state[i];
    for(int w=0;w<W;w++)dp[i][w]=g==2*k-1?good[x->ch][w]:g&1?~0ULL:0ULL;
    for(int c=0;c<x->d;c++){
      int b=x->move[c]; 
      if(g==2*k-1)for(int w=0;w<W;w++)dp[i][w]&=~good[state[b].ch][w];
      else if(g&1)for(int w=0;w<W;w++)dp[i][w]&=dp[b][w];
      else for(int w=0;w<W;w++)dp[i][w]|=dp[b][w];
    }
   }
  }
  for(int w=0;w<W;w++)if(dp[1][w]){
    if(first<0)first=block+64*w+__builtin_ctzll(dp[1][w]);
    count+=__builtin_popcountll(dp[1][w]);
    for(U z=dp[1][w];z;z&=z-1){
      int v=block+64*w+__builtin_ctzll(z);printf("mask %d\n",v); int p=__builtin_popcount(v);
      if(p<minimum){minimum=p;best=v;}if(p>max){max=p;high=v;}
      /* Test whether the good/bad flag depends only on degree sequence. */
      int law=1;
      for(int i=0;i<vars;i++)for(int j=0;j<i;j++)if(((v>>i)^(v>>j))&1){
         int same=1;for(int u=0;u<N;u++)if(__builtin_popcount(rep[k][i]&mask[u])!=__builtin_popcount(rep[k][j]&mask[u]))same=0;
         if(same)law=0;
      }
      if(law&&bydegree<0)bydegree=v;
    }
  }
 }
 printf("min %d at %d, max %d at %d by degree %d\n",minimum,best,max,high,bydegree);
 printf("k=%d count=%lld first=%d\n",k,count,first);fflush(stdout);
}
int main(void){build();for(int i=0;i<size[7];i++)printf("type %d %d\n",i,rep[7][i]);scan(7);return 0;}
