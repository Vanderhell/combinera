#include "../include/pc_cantor_unpair_u32.h"
#include "../../0118_rm_cantor_pair_u32/implementation/pc_cantor_pair_u32.h"
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t x=77u,y=88u;
 CHECK(pc_cantor_unpair_u32(0u,&x,&y)&&x==0u&&y==0u);
 CHECK(pc_cantor_unpair_u32(1u,&x,&y)&&x==1u&&y==0u);
 CHECK(pc_cantor_unpair_u32(2u,&x,&y)&&x==0u&&y==1u);
 CHECK(pc_cantor_unpair_u32(UINT32_MAX,&x,&y)&&x==55607u&&y==37074u);
 for(uint32_t n=0;n<65536u;++n){CHECK(pc_cantor_unpair_u32(n,&x,&y));uint32_t back=0;CHECK(pc_cantor_pair_u32(x,y,&back)&&back==n);}
 x=77u;y=88u;CHECK(!pc_cantor_unpair_u32(0u,0,&y)&&y==88u);
 CHECK(!pc_cantor_unpair_u32(0u,&x,0)&&x==77u);
 CHECK(!pc_cantor_unpair_u32(0u,&x,&x)&&x==77u);
 return 0;
}
