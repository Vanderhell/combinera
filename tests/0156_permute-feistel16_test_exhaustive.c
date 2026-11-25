#include <combinera/permute_feistel16.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
    const uint32_t keys[]={0u,1u,UINT32_MAX,UINT32_C(0x12345678),UINT32_C(0xA5A5F00D)};
    for(unsigned k=0u;k<sizeof(keys)/sizeof(keys[0]);++k){static bool seen[65536];for(unsigned i=0u;i<65536u;++i)seen[i]=false;for(uint32_t value=0u;value<65536u;++value){const uint16_t output=combinera_permute_feistel16((uint16_t)value,keys[k]);CHECK(!seen[output]);seen[output]=true;}for(unsigned i=0u;i<65536u;++i)CHECK(seen[i]);}
    CHECK(combinera_permute_feistel16(0u,0u)==UINT16_C(0x7A8F));
    return 0;
}
