#ifndef RM_CYCLE_DECOMPOSE_SMALL_U32_H
#define RM_CYCLE_DECOMPOSE_SMALL_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Label each permutation element by its cycle; labels follow first unseen index. n=1..32. */
bool pc_cycle_decompose_small_u32(const uint32_t *permutation,size_t length,uint8_t *cycle_of,uint8_t *cycle_count);
#endif
