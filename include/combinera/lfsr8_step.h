#ifndef COMBINERA_API_LFSR8_STEP_H
#define COMBINERA_API_LFSR8_STEP_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* One right-shift Galois LFSR step using maximal-length feedback mask 0xB8. */
uint8_t combinera_lfsr8_step(uint8_t state);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_LFSR8_STEP_H */
