#include <combinera/lfsr24_step.h>

uint32_t combinera_lfsr24_step(uint32_t state)
{
    state &= UINT32_C(0x00FFFFFF);
    return (state >> 1u) ^ ((state & 1u) != 0u ? UINT32_C(0x0080000D) : 0u);
}
