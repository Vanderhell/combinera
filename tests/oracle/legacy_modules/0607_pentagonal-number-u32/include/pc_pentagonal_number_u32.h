#ifndef RM_PENTAGONAL_NUMBER_U32_H
#define RM_PENTAGONAL_NUMBER_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Store n*(3*n-1)/2 exactly in uint64; false on output overflow/null. */
bool pc_pentagonal_number_u32(uint32_t n, uint64_t *value);
#endif
