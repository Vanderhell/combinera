#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <combinera/permutation_apply_u32.h>
static unsigned long long count;
static int walk(uint32_t*v,uint32_t*p,unsigned n,unsigned at){if(at==n){uint32_t o[32];if(!combinera_permutation_apply_u32(v,p,n,o))return 0;for(unsigned i=0;i<n;i++)if(o[i]!=v[p[i]])return 0;count++;return 1;}for(unsigned j=at;j<n;j++){uint32_t t=p[at];p[at]=p[j];p[j]=t;if(!walk(v,p,n,at+1))return 0;t=p[at];p[at]=p[j];p[j]=t;}return 1;}
int main(void){uint32_t v[32],p[32];for(unsigned n=1;n<=8;n++){for(unsigned i=0;i<n;i++){v[i]=i*17u+3u;p[i]=i;}if(!walk(v,p,n,0))return 1;}uint32_t dup[]={0,0},vals[]={11,22},out[]={7,8};if(combinera_permutation_apply_u32(vals,dup,2,out)||out[0]!=7||out[1]!=8||combinera_permutation_apply_u32(NULL,dup,2,out)||combinera_permutation_apply_u32(vals,dup,0,out))return 2;uint32_t a[]={10,20,30},q[]={2,0,1};if(!combinera_permutation_apply_u32(a,q,3,a)||a[0]!=30||a[1]!=10||a[2]!=20)return 3;printf("%llu exhaustive apply cases, invalid preservation, alias PASS\n",count);return 0;}
