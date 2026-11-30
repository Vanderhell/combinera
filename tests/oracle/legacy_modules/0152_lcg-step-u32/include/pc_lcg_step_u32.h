#ifndef RM_LCG_STEP_U32_H
#define RM_LCG_STEP_U32_H
#include <stdint.h>
/* Compute one LCG transition: multiplier * state + increment modulo 2^32. */
uint32_t pc_lcg_step_u32(uint32_t state, uint32_t multiplier, uint32_t increment);
#endif
