#ifndef RM_PERMUTE_FEISTEL32_H
#define RM_PERMUTE_FEISTEL32_H
#include <stdint.h>
/* Four-round keyed 32-bit Feistel permutation; not a cipher. */
uint32_t pc_permute_feistel32(uint32_t value, uint32_t key);
#endif
