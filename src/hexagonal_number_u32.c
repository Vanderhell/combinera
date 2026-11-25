#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <combinera/hexagonal_number_u32.h>
bool combinera_hexagonal_number_u32(uint32_t n,uint64_t*out){uint64_t a=n,b;if(!out)return false;if(n==0){*out=0;return true;}b=2u*(uint64_t)n-1u;if(a>UINT64_MAX/b)return false;*out=a*b;return true;}
