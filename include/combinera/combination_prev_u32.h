#ifndef COMBINERA_API_COMBINATION_PREV_U32_H
#define COMBINERA_API_COMBINATION_PREV_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Previous combination in lexicographic order, values in [0,universe), 1<=k<=universe<=32. */
bool combinera_combination_prev_u32(uint32_t *values,size_t k,uint32_t universe);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_COMBINATION_PREV_U32_H */
