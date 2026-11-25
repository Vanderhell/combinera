#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/permutation_inverse_u32.h>
static uint64_t tested;
static int check(uint32_t *p,unsigned n){uint32_t q[32],r[32];if(!combinera_permutation_inverse_u32(p,n,q))return 0;for(unsigned i=0;i<n;i++)r[q[i]]=i;for(unsigned i=0;i<n;i++)if(p[q[i]]!=i||r[i]!=p[i])return 0;tested++;return 1;}
static int perm(uint32_t*p,unsigned n,unsigned at){if(at==n)return check(p,n);for(unsigned i=at;i<n;i++){uint32_t t=p[i];p[i]=p[at];p[at]=t;if(!perm(p,n,at+1))return 0;t=p[i];p[i]=p[at];p[at]=t;}return 1;}
int main(void){uint32_t p[32];for(unsigned n=1;n<=8;n++){for(unsigned i=0;i<n;i++)p[i]=i;if(!perm(p,n,0))return 1;}uint32_t bad[]={0,2,2},out[]={7,8,9};if(combinera_permutation_inverse_u32(bad,3,out)||out[0]!=7||out[1]!=8||out[2]!=9||combinera_permutation_inverse_u32(NULL,1,out)||combinera_permutation_inverse_u32((uint32_t[]){0},1,NULL)||combinera_permutation_inverse_u32((uint32_t[]){0},0,out)||combinera_permutation_inverse_u32((uint32_t[]){0},33,out))return 2;uint32_t alias[]={2,0,1};int alias_ok=combinera_permutation_inverse_u32(alias,3,alias);if(!alias_ok||alias[0]!=1||alias[1]!=2||alias[2]!=0){printf("alias diagnostic: ok=%d out=%u,%u,%u\n",alias_ok,(unsigned)alias[0],(unsigned)alias[1],(unsigned)alias[2]);return 3;}printf("%llu exhaustive inverses + invalid preservation + alias PASS\n",(unsigned long long)tested);return 0;}
