#include <combinera/permute_affine_u32.h>
#include <stddef.h>

bool combinera_permute_affine_u32(uint32_t value, uint32_t multiplier, uint32_t increment, uint32_t *permuted)
{
    if (permuted == NULL || (multiplier & 1u) == 0u) return false;
    *permuted = value * multiplier + increment;
    return true;
}
