#ifndef COMBINERA_API_COMPOSITION_COUNT_U32_H
#define COMBINERA_API_COMPOSITION_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Count ordered positive-part compositions; (0,0) is the empty composition. */
bool combinera_composition_count_u32(uint32_t total, uint32_t parts, uint32_t *count);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_COMPOSITION_COUNT_U32_H */
