#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){
 int v=atoi(argv[1]); int E=0; int ea[64],eb[64];
 for(int i=0;i<v;i++)for(int j=i+1;j<v;j++){ea[E]=i;eb[E]=j;E++;}
 int need=2*v-2;
 uint32_t submask[256]; int lim[256];
 for(int mask=0;mask<(1<<v);mask++){uint32_t m=0;for(int t=0;t<E;t++)if((mask>>ea[t]&1)&&(mask>>eb[t]&1))m|=1u<<t;submask[mask]=m;int s=__builtin_popcount(mask);lim[mask]=(s>=2&&s<v)?2*s-3:100;}
 long long cnt=0;
 uint64_t comb=(need==64?~0ULL:((1ULL<<need)-1));
 uint64_t limit=1ULL<<E;
 for(;comb<limit;){
   uint32_t c=(uint32_t)comb;
   int deg[16]={0};
   for(int t=0;t<E;t++)if(c>>t&1){deg[ea[t]]++;deg[eb[t]]++;}
   int ok=1; for(int i=0;i<v;i++)if(deg[i]<3)ok=0;
   if(ok)for(int mask=0;mask<(1<<v);mask++)if(__builtin_popcount(c&submask[mask])>lim[mask]){ok=0;break;}
   if(ok)cnt++;
   uint64_t x=comb&-comb; uint64_t y=comb+x; if(y==0)break;
   comb=((comb&~y)/x>>1)|y;
 }
 printf("v=%d labelled=%lld (method B)\n",v,cnt);return 0;
}
