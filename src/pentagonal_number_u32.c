#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <combinera/pentagonal_number_u32.h>
bool combinera_pentagonal_number_u32(uint32_t n,uint64_t*out){uint64_t a=n,b;if(!out)return false;if(n==0){*out=0;return true;}b=3u*(uint64_t)n-1u;if((n&1u)==0u)a/=2u;else b/=2u;if(a!=0u&&b>UINT64_MAX/a)return false;*out=a*b;return true;}
