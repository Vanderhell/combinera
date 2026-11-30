#ifndef RM_LFSR64_STEP_H
#define RM_LFSR64_STEP_H
#include <stdint.h>
/* One right-shift Galois LFSR step using maximal-length 64-bit mask
 * 0x800000000000000D. */
uint64_t pc_lfsr64_step(uint64_t state);
#endif
