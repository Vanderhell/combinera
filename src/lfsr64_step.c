#include <combinera/lfsr64_step.h>

uint64_t combinera_lfsr64_step(uint64_t state)
{
    return (state >> 1u) ^ ((state & UINT64_C(1)) != 0u
        ? UINT64_C(0x800000000000000D) : UINT64_C(0));
}
