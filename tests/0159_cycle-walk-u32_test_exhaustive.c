#include <combinera/cycle_walk_u32.h>
#include <assert.h>
#include <stdint.h>
typedef struct { uint32_t mask,a,c; } cfg;
static uint32_t affine(uint32_t x, void *p){cfg *q=(cfg*)p;return (q->a*x+q->c)&q->mask;}
int main(void){uint32_t lim,a,c,x,y;cfg q;
#ifdef COMBINERA_EMBEDDED_TEST
 const uint32_t max_lim=32u,a_step=32u,c_step=32u;
#else
 const uint32_t max_lim=255u,a_step=2u,c_step=1u;
#endif
 for(lim=1;lim<=max_lim;++lim){q.mask=255u;for(a=1;a<256u;a+=a_step)for(c=0;c<256u;c+=c_step){uint8_t seen[255]={0};q.a=a;q.c=c;for(x=0;x<lim;++x){y=UINT32_MAX;assert(combinera_cycle_walk_u32(x,lim,256u,affine,&q,&y));assert(y<lim&&!seen[y]);seen[y]=1;}for(x=0;x<lim;++x)assert(seen[x]);}}
 q.mask=255u;q.a=1u;q.c=1u;y=77u;assert(!combinera_cycle_walk_u32(0u,1u,1u,affine,&q,&y)&&y==77u);
 assert(!combinera_cycle_walk_u32(0u,0u,1u,affine,&q,&y));assert(!combinera_cycle_walk_u32(1u,1u,2u,affine,&q,&y));assert(!combinera_cycle_walk_u32(0u,1u,0u,affine,&q,&y));assert(!combinera_cycle_walk_u32(0u,1u,1u,0,&q,&y));assert(!combinera_cycle_walk_u32(0u,1u,1u,affine,&q,0));return 0;}
