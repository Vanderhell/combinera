#ifndef RM_CYCLE_WALK_U32_H
#define RM_CYCLE_WALK_U32_H
#include <stdbool.h>
#include <stdint.h>
typedef uint32_t (*pc_permute_u32_fn)(uint32_t value, void *context);
/* Bounded cycle walking over [0, limit); callback must be a permutation. */
bool pc_cycle_walk_u32(uint32_t input, uint32_t limit, uint32_t max_steps,
                       pc_permute_u32_fn permute, void *context,
                       uint32_t *output);
#endif
