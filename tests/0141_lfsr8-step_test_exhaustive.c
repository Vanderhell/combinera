#include <combinera/lfsr8_step.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint8_t oracle(uint8_t state)
{
    uint8_t shifted=(uint8_t)(state>>1u);
    return (uint8_t)(shifted^((state&1u)!=0u?UINT8_C(0xB8):0u));
}
int main(void)
{
    bool seen[256]={false};
    for(unsigned state=0u;state<256u;++state)CHECK(combinera_lfsr8_step((uint8_t)state)==oracle((uint8_t)state));
    uint8_t state=1u;
    for(unsigned i=0u;i<255u;++i){CHECK(state!=0u&&!seen[state]);seen[state]=true;state=combinera_lfsr8_step(state);}
    CHECK(state==1u);
    for(unsigned value=1u;value<256u;++value)CHECK(seen[value]);
    CHECK(combinera_lfsr8_step(0u)==0u);
    return 0;
}
