#include <combinera/derangement_count_u32.h>
bool combinera_derangement_count_u32(uint32_t n,uint32_t *count){if(!count||n>13u)return false;uint32_t a=1u,b=0u;if(n==0u){*count=1u;return true;}for(uint32_t k=2u;k<=n;k++){uint32_t c=(k-1u)*(a+b);a=b;b=c;}*count=b;return true;}
