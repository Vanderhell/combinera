#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/partition_count_small_u32.h>
static int64_t ref[128];
static void init_ref(void){ref[0]=1;for(int32_t n=1;n<=127;n++){int64_t sum=0;for(int32_t k=1;;k++){int32_t g1=k*(3*k-1)/2;if(g1>n)break;int64_t sign=(k&1)?1:-1;sum+=sign*ref[n-g1];int32_t g2=k*(3*k+1)/2;if(g2<=n)sum+=sign*ref[n-g2];}ref[n]=sum;}}
int main(void){init_ref();for(uint32_t n=0;n<=127u;n++){uint32_t got=UINT32_MAX;if(!combinera_partition_count_small_u32(n,&got)||(int64_t)got!=ref[n])return 1;if(n>1u&&got<ref[n-1u])return 2;}const uint32_t known_n[]={0,1,2,3,4,5,10,20,50,100,120,127};const uint32_t known_p[]={1,1,2,3,5,7,42,627,204226,190569292,1844349560,3913864295};for(unsigned i=0;i<12u;i++){uint32_t got=0;if(!combinera_partition_count_small_u32(known_n[i],&got)||got!=known_p[i])return 3;}uint32_t out=77u;if(combinera_partition_count_small_u32(128u,&out)||out!=77u||combinera_partition_count_small_u32(0u,NULL))return 4;puts("all p(0..127) vs Euler pentagonal recurrence + known values/monotonicity + uint32 overflow boundary PASS");return 0;}
