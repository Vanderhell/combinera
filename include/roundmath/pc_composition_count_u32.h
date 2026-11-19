#ifndef RM_COMPOSITION_COUNT_U32_H
#define RM_COMPOSITION_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Count ordered positive-part compositions; (0,0) is the empty composition. */
bool pc_composition_count_u32(uint32_t total, uint32_t parts, uint32_t *count);
#endif
