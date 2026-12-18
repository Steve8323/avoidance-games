/* Independent labeled-board solver. The only symmetry used is alternation
   of whose move it is. Edge indices in lexicographic order, AB AC ... EF. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define FULL 32767
enum { DRAW = 0, UNKNOWN = 100 };
static int8_t memo[14348907];  /* 3^15 */
static int edge[6][6],power[32768],seen;
static char forbidden[32768],labels[15][3];
static int count(int m){return __builtin_popcount((unsigned)m);}
static int init(void){
    int i=0;
    for(int a=0;a<6;a++)for(int b=a+1;b<6;b++){
        labels[i][0]='A'+a;labels[i][1]='A'+b;
        edge[a][b]=edge[b][a]=1<<i++;
    }
    for(int m=1,p=1;m<=FULL;m*=2,p*=3)
        for(int j=0;j<m;j++)power[m+j]=p+power[j];
    return 0;
}
static int perm[6];
static void forbid(int a,int b,int k,int taken){
    if(k==6){
        int x=0,y=0;
        for(int i=0;i<6;i++)for(int j=i+1;j<6;j++){
            if(a&edge[i][j])x|=edge[perm[i]][perm[j]];
            if(b&edge[i][j])y|=edge[perm[i]][perm[j]];
        }
        forbidden[x]=forbidden[y]=1;return;
    }
    for(int i=0;i<6;i++)if(!(taken>>i&1)){
        perm[k]=i;forbid(a,b,k+1,taken|(1<<i));
    }
}
static int geometry(int m){
    /* Direct rule for the main example, independent of graph matching. */
    for(int a=0;a<6;a++)for(int b=0;b<a;b++)if(m&edge[a][b]){
        for(int c=0;c<6;c++)if(c!=a&&c!=b){
            if((m&edge[a][c])&&(m&edge[b][c]))return 1;
            int spokes=0;
            for(int d=0;d<6;d++)if(d!=a&&d!=b&&d!=c&&(m&edge[c][d]))spokes++;
            if(spokes==3)return 1;
        }
    }
    return 0;
}
/* Positive for a forced win, negative for a loss. Magnitude is 16 minus
   the number of occupied edges at the loss. Prefer fast wins, slow losses. */
static int minimax(int x,int y){
    int code=power[x]+2*power[y];
    if(memo[code]!=UNKNOWN)return memo[code];
    seen++;
    int avail=FULL^x^y, best=avail?-16:DRAW;
    while(avail){
        int e=avail&-avail;avail^=e;
        int v=forbidden[x|e]?count(x|y)-15:-minimax(y,x|e);
        if(v>best)best=v;
    }
    return memo[code]=best;
}
static void play(int x,int y){
    int score=minimax(x,y);
    for(int i=0;i<15;i++){
        int e=1<<i;
        if((x|y)&e)continue;
        int v=forbidden[x|e]?count(x|y)-15:-minimax(y,x|e);
        if(score!=v)continue;
        printf(" %s",labels[i]);
        if(forbidden[x|e])printf(" loses");else play(y,x|e);
        return;
    }
}
static int solve(int a,int b,int sign){
    memset(forbidden,0,sizeof forbidden);
    memset(memo,UNKNOWN,sizeof memo);
    forbid(a,b,0,0);
    for(int m=0;m<=FULL;m++){
        for(int bits=m;bits;bits&=bits-1)
            forbidden[m]|=forbidden[m^(bits&-bits)];
        if(a==28672&&b==6416)assert(geometry(m)==forbidden[m]);
    }
    seen=0;
    int v=minimax(0,0);
    printf("%d %d, labeled safe states %d, score %+d, ",a,b,seen,v);
    if(v)printf("%s forces loss at ply %d",v>0?"First":"Second",16-(v<0?-v:v));
    else printf("draw");
    printf("\nExample line");play(0,0);printf("\n");
    assert((v>0)-(v<0)==sign);
    if(a==28672&&b==6416){
        for(int e=1;e<=FULL;e*=2)assert(-minimax(0,e)==v);
        for(int f=2;f<=512;f*=256){
            printf("After AB %s, winning edges",labels[__builtin_ctz(f)]);
            for(int i=1;i<15;i++)if(f!=(1<<i)&&minimax(f,1|(1<<i))<0)printf(" %s",labels[i]);
            printf("\n");
        }
    }
    return v;
}
int main(void){
    init();
    solve(28672,28672,-1);
    solve(28672,6416,1);
    solve(28672,13584,1);
    solve(30720,6416,1);
    solve(30720,13584,1);
    solve(6416,29952,1);
    puts("PASS exact outcomes, including triangle-only control");
}
