#ifndef COMBINERA_API_CYCLE_WALK_U32_H
#define COMBINERA_API_CYCLE_WALK_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t (*combinera_permute_u32_fn)(uint32_t value, void *context);
/* Bounded cycle walking over [0, limit); callback must be a permutation. */
bool combinera_cycle_walk_u32(uint32_t input, uint32_t limit, uint32_t max_steps,
                       combinera_permute_u32_fn permute, void *context,
                       uint32_t *output);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_CYCLE_WALK_U32_H */
