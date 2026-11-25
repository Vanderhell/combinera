#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/composition_count_u32.h>

static uint64_t memo[25][25];
static uint8_t seen[25][25];
static uint64_t brute_positive(uint32_t total,uint32_t parts)
{
    if(parts==0u)return total==0u?1u:0u;
    if(total<parts)return 0u;
    if(seen[total][parts])return memo[total][parts];
    uint64_t ways=0u;
    for(uint32_t first=1u;first<=total-parts+1u;++first)ways+=brute_positive(total-first,parts-1u);
    seen[total][parts]=1u;memo[total][parts]=ways;return ways;
}
static int check(uint32_t total,uint32_t parts){uint32_t got=UINT32_MAX;uint64_t expected=brute_positive(total,parts);int ok=combinera_composition_count_u32(total,parts,&got);return expected<=UINT32_MAX?(ok&&got==expected):(!ok&&got==UINT32_MAX);}
int main(void){for(uint32_t t=0;t<=24u;t++)for(uint32_t p=0;p<=t+1u;p++)if(!check(t,p))return 1;uint32_t out=77u;if(!combinera_composition_count_u32(0u,0u,&out)||out!=1u||!combinera_composition_count_u32(UINT32_MAX,1u,&out)||out!=1u||!combinera_composition_count_u32(UINT32_MAX,2u,&out)||out!=UINT32_MAX-1u||!combinera_composition_count_u32(UINT32_MAX,UINT32_MAX,&out)||out!=1u||!combinera_composition_count_u32(35u,18u,&out)||out!=UINT32_C(2333606220))return 2;out=77u;if(combinera_composition_count_u32(36u,18u,&out)||out!=77u||combinera_composition_count_u32(1u,1u,NULL))return 3;puts("small exhaustive recurrence oracle + uint32 overflow boundaries + empty/zero/large endpoints PASS");return 0;}
