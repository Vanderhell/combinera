#ifndef COMBINERA_API_LFSR_JUMP_U32_H
#define COMBINERA_API_LFSR_JUMP_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Apply `steps` iterations of the right-shift Galois LFSR transition
 * (state >> 1) ^ (state & 1 ? feedback_mask : 0). */
uint32_t combinera_lfsr_jump_u32(uint32_t state, uint32_t feedback_mask, uint32_t steps);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_LFSR_JUMP_U32_H */
