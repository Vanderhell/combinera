#include <combinera/lfsr_jump_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
static uint32_t step(uint32_t s,uint32_t m){return (s>>1u)^((s&1u)!=0u?m:0u);}
int main(void)
{
    CHECK(combinera_lfsr_jump_u32(UINT32_C(0x12345678),UINT32_C(0xB8),0u)==UINT32_C(0x12345678));
    for(uint32_t s=0u;s<256u;++s){uint32_t expected=s;for(uint32_t n=0u;n<=255u;++n){CHECK(combinera_lfsr_jump_u32(s,UINT32_C(0xB8),n)==expected);expected=step(expected,UINT32_C(0xB8));}}
    uint32_t seed=UINT32_C(0xFFFFFFFF);
    for(uint32_t mask=0u;mask<256u;++mask)for(unsigned i=0u;i<256u;++i){seed=seed*UINT32_C(1664525)+UINT32_C(1013904223);const uint32_t s=seed;const uint32_t n=i;uint32_t expected=s;for(uint32_t j=0u;j<n;++j)expected=step(expected,mask);CHECK(combinera_lfsr_jump_u32(s,mask,n)==expected);}
    CHECK(combinera_lfsr_jump_u32(0u,UINT32_MAX,UINT32_MAX)==0u);
    return 0;
}
