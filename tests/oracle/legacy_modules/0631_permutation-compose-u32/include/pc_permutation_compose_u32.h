#ifndef RM_PERMUTATION_COMPOSE_U32_H
#define RM_PERMUTATION_COMPOSE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Compute result = first after second: result[i] = first[second[i]], length 1..32. */
bool pc_permutation_compose_u32(const uint32_t *first, const uint32_t *second, size_t length, uint32_t *result);
#endif
