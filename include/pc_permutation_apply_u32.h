#ifndef RM_PERMUTATION_APPLY_U32_H
#define RM_PERMUTATION_APPLY_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Gather values in permutation order: result[i] = values[permutation[i]], n=1..32. */
bool pc_permutation_apply_u32(const uint32_t *values,const uint32_t *permutation,size_t length,uint32_t *result);
#endif
