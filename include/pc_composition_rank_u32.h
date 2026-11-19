#ifndef RM_COMPOSITION_RANK_U32_H
#define RM_COMPOSITION_RANK_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Rank a positive composition by the colex rank of its separator positions. */
bool pc_composition_rank_u32(uint32_t total, const uint32_t *parts,
                             uint32_t part_count, uint32_t *rank);
#endif
