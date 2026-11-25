#include <combinera/lfsr64_step.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint64_t oracle(uint64_t s){const uint64_t f=s&UINT64_C(1);return (s>>1u)^(f?UINT64_C(0x800000000000000D):UINT64_C(0));}
int main(void)
{
    const uint64_t cases[]={0u,1u,2u,UINT64_MAX,UINT64_C(0x8000000000000000),UINT64_C(0x0123456789ABCDEF)};
    for(unsigned i=0u;i<sizeof(cases)/sizeof(cases[0]);++i)CHECK(combinera_lfsr64_step(cases[i])==oracle(cases[i]));
    uint64_t state=1u;
    for(uint32_t i=0u;i<1000000u;++i)state=combinera_lfsr64_step(state);
    CHECK(state==UINT64_C(0xE01F8AB46AF925E2));
    return 0;
}
