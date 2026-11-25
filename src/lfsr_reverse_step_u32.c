#include <combinera/lfsr_reverse_step_u32.h>
#include <stddef.h>

bool combinera_lfsr_reverse_step_u32(uint32_t state, uint32_t feedback_mask, uint32_t *previous)
{
    if (previous == NULL || (feedback_mask & UINT32_C(0x80000000)) == 0u) return false;
    const uint32_t low_bit = state >> 31u;
    const uint32_t shifted = state ^ (low_bit != 0u ? feedback_mask : 0u);
    *previous = (shifted << 1u) | low_bit;
    return true;
}
