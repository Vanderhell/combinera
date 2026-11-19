#ifndef RM_PERMUTE_AFFINE_U32_H
#define RM_PERMUTE_AFFINE_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Apply value -> multiplier*value + increment modulo 2^32. A multiplier
 * must be odd for this map to be a permutation. Failure preserves output. */
bool pc_permute_affine_u32(uint32_t value, uint32_t multiplier, uint32_t increment, uint32_t *permuted);
#endif
