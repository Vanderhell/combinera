#ifndef COMBINERA_API_COMPOSITION_RANK_U32_H
#define COMBINERA_API_COMPOSITION_RANK_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rank a positive composition by the colex rank of its separator positions. */
bool combinera_composition_rank_u32(uint32_t total, const uint32_t *parts,
                             uint32_t part_count, uint32_t *rank);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_COMPOSITION_RANK_U32_H */
