#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/cycle_decompose_small_u32.h>
static unsigned long long cases;
static void sw(uint32_t*p,unsigned a,unsigned b){uint32_t t=p[a];p[a]=p[b];p[b]=t;}
static int walk(uint32_t*p,unsigned n,unsigned at){if(at==n){uint8_t l[32],c;if(!combinera_cycle_decompose_small_u32(p,n,l,&c))return 0;uint32_t seen=0;unsigned groups=0;for(unsigned i=0;i<n;i++)if(!(seen&(UINT32_C(1)<<i))){groups++;unsigned j=i;do{if(l[j]!=l[i])return 0;seen|=UINT32_C(1)<<j;j=p[j];}while(j!=i);}if(groups!=c)return 0;cases++;return 1;}for(unsigned i=at;i<n;i++){sw(p,at,i);if(!walk(p,n,at+1))return 0;sw(p,at,i);}return 1;}
int main(void){uint32_t p[32];for(unsigned n=1;n<=8;n++){for(unsigned i=0;i<n;i++)p[i]=i;if(!walk(p,n,0))return 1;}uint32_t bad[]={0,0};uint8_t labels[]={77,77},count=88;if(combinera_cycle_decompose_small_u32(bad,2,labels,&count)||labels[0]!=77||labels[1]!=77||count!=88||combinera_cycle_decompose_small_u32(NULL,1,labels,&count))return 2;printf("%llu exhaustive cycle decompositions + invalid preservation PASS\n",cases);return 0;}
