#ifndef RM_LFSR24_STEP_H
#define RM_LFSR24_STEP_H
#include <stdint.h>
/* One right-shift Galois LFSR step using maximal-length 24-bit mask 0x80000D.
 * Only the low 24 input bits are state; upper bits are discarded. */
uint32_t pc_lfsr24_step(uint32_t state);
#endif
