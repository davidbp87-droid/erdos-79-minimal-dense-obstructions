#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int v,E,edges[64][2],deg[16],chosen[64];
long long cnt=0; long long girthcnt[16]={0};
int subcnt[256]; // edges inside subset mask (v<=8)
int girth(){
 int best=99;
 // BFS from each vertex
 for(int s=0;s<v;s++){
   int dist[16],par[16]; for(int i=0;i<v;i++){dist[i]=-1;par[i]=-1;}
   int q[16],qh=0,qt=0; q[qt++]=s; dist[s]=0;
   while(qh<qt){int u=q[qh++];
     for(int t=0;t<E;t++) if(chosen[t]){
       int a=edges[t][0],b=edges[t][1],w=-1;
       if(a==u)w=b; else if(b==u)w=a; else continue;
       if(dist[w]<0){dist[w]=dist[u]+1;par[w]=u;q[qt++]=w;}
       else if(par[u]!=w && par[w]!=u){int cyc=dist[u]+dist[w]+1; if(cyc<best)best=cyc;}
     }
   }
 }
 return best;
}
void rec(int pos,int left){
 if(left==0){
   for(int i=0;i<v;i++) if(deg[i]<3) return;
   cnt++; int g=girth(); if(g<16)girthcnt[g]++;
   return;
 }
 if(pos>=E) return;
 if(E-pos<left) return;
 // degree feasibility: remaining incident edges
 // include edge pos if subset density allows
 int a=edges[pos][0],b=edges[pos][1];
 int ok=1;
 for(int mask=0;mask<(1<<v);mask++){
   if((mask>>a&1)&&(mask>>b&1)){
     int s=__builtin_popcount(mask);
     if(s>=2 && s<v && subcnt[mask]+1>2*s-3){ok=0;break;}
   }
 }
 if(ok){
   chosen[pos]=1;deg[a]++;deg[b]++;
   for(int mask=0;mask<(1<<v);mask++) if((mask>>a&1)&&(mask>>b&1)) subcnt[mask]++;
   rec(pos+1,left-1);
   for(int mask=0;mask<(1<<v);mask++) if((mask>>a&1)&&(mask>>b&1)) subcnt[mask]--;
   deg[a]--;deg[b]--;chosen[pos]=0;
 }
 // exclude: prune if some vertex cannot reach degree 3
 int can=1;
 for(int i=0;i<v;i++){
   int rem=0; for(int t=pos+1;t<E;t++) if(edges[t][0]==i||edges[t][1]==i) rem++;
   if(deg[i]+rem<3){can=0;break;}
 }
 if(can) rec(pos+1,left);
}
int main(int argc,char**argv){
 v=atoi(argv[1]); E=0;
 for(int i=0;i<v;i++)for(int j=i+1;j<v;j++){edges[E][0]=i;edges[E][1]=j;E++;}
 rec(0,2*v-2);
 printf("v=%d labelled=%lld girth:",v,cnt);
 for(int g=3;g<10;g++) if(girthcnt[g]) printf(" %d:%lld",g,girthcnt[g]);
 printf("\n");return 0;
}
