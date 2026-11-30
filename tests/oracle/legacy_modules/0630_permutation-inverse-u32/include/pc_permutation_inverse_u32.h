#ifndef RM_PERMUTATION_INVERSE_U32_H
#define RM_PERMUTATION_INVERSE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Validate and invert a permutation of [0,length), with length 1..32. */
bool pc_permutation_inverse_u32(const uint32_t *permutation, size_t length, uint32_t *inverse);
#endif
