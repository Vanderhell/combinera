#include "pc_lfsr8_step.h"

uint8_t pc_lfsr8_step(uint8_t state)
{
    return (uint8_t)((state >> 1u) ^ ((state & 1u) != 0u ? UINT8_C(0xB8) : 0u));
}
