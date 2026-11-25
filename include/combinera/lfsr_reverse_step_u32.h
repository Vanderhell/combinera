#ifndef COMBINERA_API_LFSR_REVERSE_STEP_U32_H
#define COMBINERA_API_LFSR_REVERSE_STEP_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Reverse one right-shift Galois step. Returns false when feedback_mask's
 * high bit is clear (transition is not invertible) or previous is null. */
bool combinera_lfsr_reverse_step_u32(uint32_t state, uint32_t feedback_mask, uint32_t *previous);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_LFSR_REVERSE_STEP_U32_H */
