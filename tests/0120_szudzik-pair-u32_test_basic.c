#include <combinera/szudzik_pair_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(v) do { if (!(v)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
    uint32_t out=99u;
    CHECK(combinera_szudzik_pair_u32(0u,0u,&out)&&out==0u);
    CHECK(combinera_szudzik_pair_u32(1u,0u,&out)&&out==2u);
    CHECK(combinera_szudzik_pair_u32(0u,1u,&out)&&out==1u);
    CHECK(combinera_szudzik_pair_u32(65535u,65535u,&out)&&out==UINT32_MAX);
    CHECK(!combinera_szudzik_pair_u32(65536u,0u,&out)&&out==UINT32_MAX);
    CHECK(combinera_szudzik_pair_u32(0u,65535u,&out)&&out==UINT32_MAX-131070u);
    CHECK(!combinera_szudzik_pair_u32(UINT32_MAX,UINT32_MAX,&out)&&out==UINT32_MAX-131070u);
    CHECK(!combinera_szudzik_pair_u32(1u,1u,0));
    static uint8_t seen[65536]={0};
    for(uint32_t x=0;x<256u;++x) for(uint32_t y=0;y<256u;++y) {
        CHECK(combinera_szudzik_pair_u32(x,y,&out));
        const uint64_t expected=x>=y?(uint64_t)x*x+x+y:(uint64_t)y*y+x;
        CHECK(out==expected&&out<65536u&&!seen[out]);
        seen[out]=1u;
    }
    for(uint32_t i=0;i<65536u;++i) CHECK(seen[i]);
    return 0;
}
