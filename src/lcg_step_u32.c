#include <combinera/lcg_step_u32.h>

uint32_t combinera_lcg_step_u32(uint32_t state, uint32_t multiplier, uint32_t increment)
{
    return state * multiplier + increment;
}
