#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/composition_rank_u32.h>
int main(void){uint32_t a[]={2u,1u,1u},b[]={1u,2u,1u},c[]={1u,1u,2u},rank=99u;if(!combinera_composition_rank_u32(4u,a,3u,&rank)||rank!=2u)return 1;if(!combinera_composition_rank_u32(4u,b,3u,&rank)||rank!=1u)return 2;if(!combinera_composition_rank_u32(4u,c,3u,&rank)||rank!=0u)return 3;uint32_t empty=99u;if(!combinera_composition_rank_u32(0u,NULL,0u,&empty)||empty!=0u)return 4;uint32_t max_fit[18];max_fit[0]=18u;for(uint32_t i=1;i<18u;i++)max_fit[i]=1u;if(!combinera_composition_rank_u32(35u,max_fit,18u,&rank)||rank!=UINT32_C(2333606219))return 5;uint32_t large[]={UINT32_MAX-1u,1u};if(!combinera_composition_rank_u32(UINT32_MAX,large,2u,&rank)||rank!=UINT32_MAX-2u)return 6;puts("known colex ranks, empty composition, largest-fit central class, uint32 total endpoint PASS");return 0;}
