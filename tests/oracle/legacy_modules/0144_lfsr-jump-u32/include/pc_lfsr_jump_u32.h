#ifndef RM_LFSR_JUMP_U32_H
#define RM_LFSR_JUMP_U32_H
#include <stdint.h>
/* Apply `steps` iterations of the right-shift Galois LFSR transition
 * (state >> 1) ^ (state & 1 ? feedback_mask : 0). */
uint32_t pc_lfsr_jump_u32(uint32_t state, uint32_t feedback_mask, uint32_t steps);
#endif
