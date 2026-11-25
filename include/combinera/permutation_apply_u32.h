#ifndef COMBINERA_API_PERMUTATION_APPLY_U32_H
#define COMBINERA_API_PERMUTATION_APPLY_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Gather values in permutation order: result[i] = values[permutation[i]], n=1..32. */
bool combinera_permutation_apply_u32(const uint32_t *values,const uint32_t *permutation,size_t length,uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PERMUTATION_APPLY_U32_H */
