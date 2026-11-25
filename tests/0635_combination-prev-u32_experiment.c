#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/combination_prev_u32.h>
static unsigned cases;
static int walk(uint32_t*a,unsigned n,unsigned k,unsigned pos,unsigned next){if(pos==k){uint32_t x[32];for(unsigned i=0;i<k;i++)x[i]=a[i];int valid=combinera_combination_prev_u32(x,k,n);if(valid){for(unsigned i=1;i<k;i++)if(x[i]<=x[i-1])return 0;for(unsigned i=0;i<k;i++)if(x[i]>=n)return 0;}else{for(unsigned i=0;i<k;i++)if(a[i]!=i)return 0;}cases++;return 1;}for(unsigned v=next;v<=n-(k-pos);v++){a[pos]=v;if(!walk(a,n,k,pos+1,v+1))return 0;}return 1;}
int main(void){uint32_t a[32];for(unsigned n=1;n<=10;n++)for(unsigned k=1;k<=n;k++)if(!walk(a,n,k,0,0))return 1;uint32_t bad[]={0,0},out[]={0};if(combinera_combination_prev_u32(NULL,1,2)||combinera_combination_prev_u32(bad,2,4)||combinera_combination_prev_u32(out,0,1)||combinera_combination_prev_u32(out,1,33))return 2;printf("%u combinations exhaustively checked; format/range guards PASS\n",cases);return 0;}
