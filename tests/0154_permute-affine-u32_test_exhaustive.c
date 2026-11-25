#include <stddef.h>
#include <combinera/permute_affine_u32.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
    bool seen[256];
    for(uint32_t multiplier=1u;multiplier<256u;multiplier+=2u)for(uint32_t increment=0u;increment<256u;++increment){for(unsigned i=0u;i<256u;++i)seen[i]=false;for(uint32_t value=0u;value<256u;++value){uint32_t output=UINT32_MAX;CHECK(combinera_permute_affine_u32(value,multiplier,increment,&output));output&=255u;CHECK(!seen[output]);seen[output]=true;}for(unsigned i=0u;i<256u;++i)CHECK(seen[i]);}
    uint32_t output=UINT32_C(0xA5A5A5A5);
    CHECK(!combinera_permute_affine_u32(1u,2u,3u,&output)&&output==UINT32_C(0xA5A5A5A5));
    CHECK(!combinera_permute_affine_u32(1u,1u,3u,NULL));
    return 0;
}
