#ifndef COMBINERA_API_DERANGEMENT_COUNT_U32_H
#define COMBINERA_API_DERANGEMENT_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact number of derangements of n objects; supported n=0..13. */
bool combinera_derangement_count_u32(uint32_t n,uint32_t *count);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_DERANGEMENT_COUNT_U32_H */
