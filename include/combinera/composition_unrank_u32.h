#ifndef COMBINERA_API_COMPOSITION_UNRANK_U32_H
#define COMBINERA_API_COMPOSITION_UNRANK_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Decode a colex rank into an ordered positive composition. */
bool combinera_composition_unrank_u32(uint32_t total, uint32_t part_count,
                               uint32_t rank, uint32_t *parts,
                               size_t capacity);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_COMPOSITION_UNRANK_U32_H */
