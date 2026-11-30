#ifndef RM_COMBINATION_PREV_U32_H
#define RM_COMBINATION_PREV_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Previous combination in lexicographic order, values in [0,universe), 1<=k<=universe<=32. */
bool pc_combination_prev_u32(uint32_t *values,size_t k,uint32_t universe);
#endif
