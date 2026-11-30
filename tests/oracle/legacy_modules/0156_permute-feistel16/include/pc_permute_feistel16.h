#ifndef RM_PERMUTE_FEISTEL16_H
#define RM_PERMUTE_FEISTEL16_H
#include <stdint.h>
/* Four-round keyed 16-bit Feistel permutation; not a cipher. */
uint16_t pc_permute_feistel16(uint16_t value, uint32_t key);
#endif
