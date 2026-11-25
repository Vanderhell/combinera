#ifndef COMBINERA_API_LFSR24_STEP_H
#define COMBINERA_API_LFSR24_STEP_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* One right-shift Galois LFSR step using maximal-length 24-bit mask 0x80000D.
 * Only the low 24 input bits are state; upper bits are discarded. */
uint32_t combinera_lfsr24_step(uint32_t state);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_LFSR24_STEP_H */
