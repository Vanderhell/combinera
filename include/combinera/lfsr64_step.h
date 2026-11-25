#ifndef COMBINERA_API_LFSR64_STEP_H
#define COMBINERA_API_LFSR64_STEP_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* One right-shift Galois LFSR step using maximal-length 64-bit mask
 * 0x800000000000000D. */
uint64_t combinera_lfsr64_step(uint64_t state);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_LFSR64_STEP_H */
