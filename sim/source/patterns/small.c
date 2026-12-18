/* Find the smallest number of forbidden graph shapes for Sim on K6.
 * Build the complete state DAG by the orbit labelling in graphs/search.c.
 * A ply-14 survivor cannot lose on their opponent's final move. */
#define main original_search_driver
#include "../graphs/search.c"
#undef main
typedef __uint128_t Wide;
static Wide seen[1<<E], loss[NCAP], dominance[96];
static int begin[10],nexti[96],reps[96],number;
static int order[NCAP], depth[NCAP],cnt;
static Wide outcomes[NCAP];
static long long games, wins;
static Wide flag(int i){return (Wide)1<<i;}
static int weight(Wide w){return __builtin_popcountll(w)+__builtin_popcountll(w>>64);}
static int lowest(Wide w){return (U)w?__builtin_ctzll(w):64+__builtin_ctzll((U)(w>>64));}
// Generate every antichain of k distinct types, evaluating the final choice in parallel.
static void run_cases(int k,Wide prefix,Wide avail){
 if(weight(avail)<k)return;
 if(k>1){
   while(avail){
    int b=lowest(avail);avail&=avail-1;
    run_cases(k-1,prefix|flag(b),avail&~dominance[b]);
   }
   return;
 }
 games+=weight(avail);
 for(int t=0;t<cnt;t++){
    int idx=order[t], p=depth[idx];
    State *v=state+idx;
    Wide child=0;
    if(p==14)child=0;
    else if(p%2){
       child=~(Wide)0;
       for(int j=0;j<v->d;j++)child&=outcomes[v->move[j]];
    }else{
       for(int j=0;j<v->d;j++)child|=outcomes[v->move[j]];
    }
    Wide lost=(loss[idx]&prefix)?~(Wide)0:loss[idx];
    outcomes[idx]=p%2?child&~lost:child|lost;
 }
 for(Wide w=outcomes[1]&avail;w;w&=w-1){
    wins++;
    if(wins<60){
     printf("family");
     for(Wide z=prefix|flag(lowest(w));z;z&=z-1)printf(" %d",reps[lowest(z)]);
     printf("\n");
    }
 }
}
int main(int argc,char**argv){
 build();
 for(int p=1;p<=7;p++){
   begin[p]=number;
   for(int j=0;j<size[p];j++)reps[number++]=rep[p][j];
 }
 for(M x=1;x<(1<<E);x++){
    int s=__builtin_popcount(x);
    if(s>7)continue;
    Wide a=flag(begin[s]+type(x));
    for(M y=x;y;y&=y-1)a|=seen[x^(y&-y)];
    seen[x]=a;
 }
 for(int j=0;j<number;j++)for(int h=j+1;h<number;h++)
     if(seen[reps[h]]&flag(j))dominance[j]|=flag(h);
 for(int p=14;p>=0;p--)for(int i=1;i<=len;i++){
    State z=state[i];
    if(__builtin_popcount(z.a|z.b)!=p)continue;
    loss[i]=seen[p%2?z.a:z.b];order[cnt++]=i;depth[i]=p;
 }
 assert(cnt==len&&number==77);
 for(int k=1;k<=(argc>1?atoi(argv[1]):3);k++){
    games=0;wins=0;
    run_cases(k,0,flag(number)-1);
    printf("k=%d tested %lld antichains, wins %lld\n",k,games,wins);fflush(stdout);
    if(wins)break;
 }
 return 0;
}
