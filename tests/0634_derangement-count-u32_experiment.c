#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/derangement_count_u32.h>
static int64_t fact(unsigned n){int64_t x=1;for(unsigned i=2;i<=n;i++)x*=i;return x;}
static int64_t choose(unsigned n,unsigned k){int64_t x=1;for(unsigned i=1;i<=k;i++)x=x*(n+1u-i)/i;return x;}
int main(void){for(uint32_t n=0;n<=13;n++){int64_t ref=0;for(unsigned k=0;k<=n;k++){int64_t term=choose(n,k)*fact(n-k);ref+=(k&1u)?-term:term;}uint32_t got=0;if(!combinera_derangement_count_u32(n,&got)||got!=(uint32_t)ref)return 1;}uint32_t out=77;if(combinera_derangement_count_u32(14,&out)||out!=77||combinera_derangement_count_u32(0,NULL))return 2;const uint32_t known[]={1,0,1,2,9,44,265,1854,14833,133496,1334961,14684570,176214841,2290792932};for(unsigned n=0;n<14;n++){uint32_t x;if(!combinera_derangement_count_u32(n,&x)||x!=known[n])return 3;}puts("all derangements n=0..13 vs inclusion-exclusion + overflow/null PASS");return 0;}
