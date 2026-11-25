#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include <combinera/pentagonal_number_u32.h>
static uint32_t s=607;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int check(uint32_t n){uint64_t out=123;__uint128_t v=(__uint128_t)n*((__uint128_t)3*n-1u)/2u;int ok=v<=UINT64_MAX;int got=combinera_pentagonal_number_u32(n,&out);return got==ok&&(got?out==(uint64_t)v:out==123);}
int main(void){for(uint32_t n=0;n<=1000000;n++)if(!check(n))return 1;const uint32_t e[]={0,1,2,3,4,UINT32_MAX};for(unsigned i=0;i<6;i++)if(!check(e[i]))return 2;uint32_t lo=0,hi=UINT32_MAX;while(lo+1u<hi){uint32_t m=lo+(hi-lo)/2u;__uint128_t v=(__uint128_t)m*((__uint128_t)3*m-1u)/2u;if(v<=UINT64_MAX)lo=m;else hi=m;}if(!check(lo)||!check(hi))return 3;for(uint32_t i=0;i<1000000;i++)if(!check(rng()))return 4;if(combinera_pentagonal_number_u32(0,0))return 5;printf("1,000,001 prefix exhaustive + uint32 endpoints + overflow transition n=%u/%u +1M seeded u128 oracle PASS\\n",lo,hi);return 0;}
