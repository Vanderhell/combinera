#ifndef COMBINERA_API_PERMUTATION_COMPOSE_U32_H
#define COMBINERA_API_PERMUTATION_COMPOSE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compute result = first after second: result[i] = first[second[i]], length 1..32. */
bool combinera_permutation_compose_u32(const uint32_t *first, const uint32_t *second, size_t length, uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PERMUTATION_COMPOSE_U32_H */
