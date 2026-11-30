#ifndef RM_HEXAGONAL_NUMBER_U32_H
#define RM_HEXAGONAL_NUMBER_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Store n*(2*n-1) exactly in uint64; false on overflow/null. */
bool pc_hexagonal_number_u32(uint32_t n, uint64_t *value);
#endif
