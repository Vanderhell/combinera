#ifndef RM_LFSR8_STEP_H
#define RM_LFSR8_STEP_H
#include <stdint.h>
/* One right-shift Galois LFSR step using maximal-length feedback mask 0xB8. */
uint8_t pc_lfsr8_step(uint8_t state);
#endif
