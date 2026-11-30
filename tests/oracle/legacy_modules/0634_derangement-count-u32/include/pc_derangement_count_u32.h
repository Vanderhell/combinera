#ifndef RM_DERANGEMENT_COUNT_U32_H
#define RM_DERANGEMENT_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Exact number of derangements of n objects; supported n=0..13. */
bool pc_derangement_count_u32(uint32_t n,uint32_t *count);
#endif
