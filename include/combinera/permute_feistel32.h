#ifndef COMBINERA_API_PERMUTE_FEISTEL32_H
#define COMBINERA_API_PERMUTE_FEISTEL32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Four-round keyed 32-bit Feistel permutation; not a cipher. */
uint32_t combinera_permute_feistel32(uint32_t value, uint32_t key);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PERMUTE_FEISTEL32_H */
