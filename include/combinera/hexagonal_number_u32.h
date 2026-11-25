#ifndef COMBINERA_API_HEXAGONAL_NUMBER_U32_H
#define COMBINERA_API_HEXAGONAL_NUMBER_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Store n*(2*n-1) exactly in uint64; false on overflow/null. */
bool combinera_hexagonal_number_u32(uint32_t n, uint64_t *value);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_HEXAGONAL_NUMBER_U32_H */
