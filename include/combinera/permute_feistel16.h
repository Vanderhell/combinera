#ifndef COMBINERA_API_PERMUTE_FEISTEL16_H
#define COMBINERA_API_PERMUTE_FEISTEL16_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Four-round keyed 16-bit Feistel permutation; not a cipher. */
uint16_t combinera_permute_feistel16(uint16_t value, uint32_t key);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PERMUTE_FEISTEL16_H */
