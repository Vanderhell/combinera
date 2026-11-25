#ifndef COMBINERA_API_CYCLE_DECOMPOSE_SMALL_U32_H
#define COMBINERA_API_CYCLE_DECOMPOSE_SMALL_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Label each permutation element by its cycle; labels follow first unseen index. n=1..32. */
bool combinera_cycle_decompose_small_u32(const uint32_t *permutation,size_t length,uint8_t *cycle_of,uint8_t *cycle_count);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_CYCLE_DECOMPOSE_SMALL_U32_H */
