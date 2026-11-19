#include "../include/pc_lfsr24_step.h"
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
#define STATES (UINT32_C(1)<<24)
static uint8_t seen[STATES/8u];
static uint32_t oracle(uint32_t state)
{
    state &= UINT32_C(0x00FFFFFF);
    const uint32_t lsb=state&1u;
    return (state>>1u)^(lsb!=0u?UINT32_C(0x0080000D):0u);
}
int main(void)
{
    for(uint32_t state=0u;state<STATES;++state)CHECK(pc_lfsr24_step(state)==oracle(state));
    CHECK(pc_lfsr24_step(UINT32_C(0xAB000001))==pc_lfsr24_step(1u));
    uint32_t state=1u;
    for(uint32_t i=0u;i<STATES-1u;++i){CHECK(state!=0u);const uint32_t slot=state>>3u;const uint8_t bit=(uint8_t)(1u<<(state&7u));CHECK((seen[slot]&bit)==0u);seen[slot]|=bit;state=pc_lfsr24_step(state);}
    CHECK(state==1u);
    CHECK(pc_lfsr24_step(0u)==0u);
    return 0;
}
