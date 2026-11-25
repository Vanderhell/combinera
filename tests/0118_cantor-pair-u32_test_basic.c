#include <combinera/cantor_pair_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t out=0xdeadbeefu;
 CHECK(combinera_cantor_pair_u32(0u,0u,&out)&&out==0u);
 CHECK(combinera_cantor_pair_u32(1u,0u,&out)&&out==1u);
 CHECK(combinera_cantor_pair_u32(0u,1u,&out)&&out==2u);
 CHECK(combinera_cantor_pair_u32(55607u,37074u,&out)&&out==UINT32_MAX);
 CHECK(!combinera_cantor_pair_u32(55606u,37075u,&out)&&out==UINT32_MAX);
 CHECK(!combinera_cantor_pair_u32(92682u,0u,&out)&&out==UINT32_MAX);
 CHECK(!combinera_cantor_pair_u32(0u,92682u,&out)&&out==UINT32_MAX);
 CHECK(!combinera_cantor_pair_u32(0u,0u,0));
 return 0;
}
