#ifndef COMBINERA_API_PERMUTATION_INVERSE_U32_H
#define COMBINERA_API_PERMUTATION_INVERSE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Validate and invert a permutation of [0,length), with length 1..32. */
bool combinera_permutation_inverse_u32(const uint32_t *permutation, size_t length, uint32_t *inverse);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PERMUTATION_INVERSE_U32_H */
