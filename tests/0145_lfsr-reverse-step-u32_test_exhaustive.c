#include <stddef.h>
#include <combinera/lfsr_reverse_step_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint32_t forward(uint32_t s,uint32_t m){return (s>>1u)^((s&1u)!=0u?m:0u);}
int main(void)
{
    for(uint32_t mask=0u;mask<256u;++mask)for(uint32_t state=0u;state<256u;++state){
        const uint32_t taps=UINT32_C(0x80000000)|mask;
        const uint32_t next=forward(state,taps);uint32_t previous=UINT32_C(0xA5A5A5A5);
        CHECK(combinera_lfsr_reverse_step_u32(next,taps,&previous)&&previous==state);
    }
    uint32_t previous=UINT32_C(0xA5A5A5A5);
    CHECK(!combinera_lfsr_reverse_step_u32(1u,UINT32_C(0x7FFFFFFF),&previous)&&previous==UINT32_C(0xA5A5A5A5));
    CHECK(!combinera_lfsr_reverse_step_u32(1u,UINT32_C(0x80000000),NULL));
    return 0;
}
