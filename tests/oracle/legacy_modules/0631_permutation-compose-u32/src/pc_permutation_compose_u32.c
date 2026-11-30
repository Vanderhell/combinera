#include "pc_permutation_compose_u32.h"
static bool valid(const uint32_t *p,size_t n){if(!p)return false;uint32_t seen=0u;for(size_t i=0;i<n;i++){uint32_t v=p[i];if(v>=n)return false;uint32_t bit=UINT32_C(1)<<v;if(seen&bit)return false;seen|=bit;}return true;}
bool pc_permutation_compose_u32(const uint32_t *first,const uint32_t *second,size_t length,uint32_t *result){if(!result||length==0u||length>32u||!valid(first,length)||!valid(second,length))return false;uint32_t tmp[32];for(size_t i=0;i<length;i++)tmp[i]=first[second[i]];for(size_t i=0;i<length;i++)result[i]=tmp[i];return true;}
