#ifndef RM_COMPOSITION_UNRANK_U32_H
#define RM_COMPOSITION_UNRANK_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Decode a colex rank into an ordered positive composition. */
bool pc_composition_unrank_u32(uint32_t total, uint32_t part_count,
                               uint32_t rank, uint32_t *parts,
                               size_t capacity);
#endif
