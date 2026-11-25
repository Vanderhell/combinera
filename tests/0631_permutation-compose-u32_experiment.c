#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/permutation_compose_u32.h>
static unsigned long long tested;
static void swap(uint32_t*p,unsigned i,unsigned j){uint32_t t=p[i];p[i]=p[j];p[j]=t;}
static int inner(uint32_t*a,uint32_t*b,unsigned n,unsigned at){if(at==n){uint32_t out[32];if(!combinera_permutation_compose_u32(a,b,n,out))return 0;for(unsigned i=0;i<n;i++)if(out[i]!=a[b[i]])return 0;tested++;return 1;}for(unsigned i=at;i<n;i++){swap(b,at,i);if(!inner(a,b,n,at+1))return 0;swap(b,at,i);}return 1;}
static int outer(uint32_t*a,unsigned n,unsigned at){if(at==n){uint32_t b[32];for(unsigned i=0;i<n;i++)b[i]=i;return inner(a,b,n,0);}for(unsigned i=at;i<n;i++){swap(a,at,i);if(!outer(a,n,at+1))return 0;swap(a,at,i);}return 1;}
int main(void){uint32_t a[32];for(unsigned n=1;n<=5;n++){for(unsigned i=0;i<n;i++)a[i]=i;if(!outer(a,n,0))return 1;}uint32_t id[]={0,1,2},bad[]={0,0,2},out[]={9,8,7};if(!combinera_permutation_compose_u32(id,id,3,id)||id[0]!=0||id[1]!=1||id[2]!=2)return 2;if(combinera_permutation_compose_u32(id,bad,3,out)||out[0]!=9||out[1]!=8||out[2]!=7||combinera_permutation_compose_u32(NULL,id,3,out)||combinera_permutation_compose_u32(id,id,0,out)||combinera_permutation_compose_u32(id,id,33,out))return 3;printf("%llu exhaustive permutation pairs through n=5 + invalid/preservation/alias PASS\n",tested);return 0;}
