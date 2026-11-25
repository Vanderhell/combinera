#include <combinera/lcg_step_u32.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
    for(uint32_t state=0u;state<256u;++state)for(uint32_t multiplier=0u;multiplier<256u;++multiplier)for(uint32_t increment=0u;increment<256u;++increment){const uint8_t expected=(uint8_t)(state*multiplier+increment);CHECK((uint8_t)combinera_lcg_step_u32(state,multiplier,increment)==expected);}
    for(uint32_t multiplier=1u;multiplier<256u;multiplier+=4u)for(uint32_t increment=1u;increment<256u;increment+=2u){bool seen[256]={false};uint32_t state=0u;for(uint32_t i=0u;i<256u;++i){CHECK(!seen[state]);seen[state]=true;state=(uint8_t)combinera_lcg_step_u32(state,multiplier,increment);}CHECK(state==0u);}
    CHECK(combinera_lcg_step_u32(UINT32_MAX,UINT32_C(1664525),UINT32_C(1013904223))==UINT32_C(0x3C558D52));
    return 0;
}
