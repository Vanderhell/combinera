#ifndef COMBINERA_API_PERMUTE_AFFINE_U32_H
#define COMBINERA_API_PERMUTE_AFFINE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Apply value -> multiplier*value + increment modulo 2^32. A multiplier
 * must be odd for this map to be a permutation. Failure preserves output. */
bool combinera_permute_affine_u32(uint32_t value, uint32_t multiplier, uint32_t increment, uint32_t *permuted);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PERMUTE_AFFINE_U32_H */
