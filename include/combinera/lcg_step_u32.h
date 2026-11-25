#ifndef COMBINERA_API_LCG_STEP_U32_H
#define COMBINERA_API_LCG_STEP_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compute one LCG transition: multiplier * state + increment modulo 2^32. */
uint32_t combinera_lcg_step_u32(uint32_t state, uint32_t multiplier, uint32_t increment);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_LCG_STEP_U32_H */
