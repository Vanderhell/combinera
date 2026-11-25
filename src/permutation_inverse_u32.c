#include <stddef.h>
#include <combinera/permutation_inverse_u32.h>

bool combinera_permutation_inverse_u32(const uint32_t *permutation, size_t length, uint32_t *inverse)
{
    if (permutation == NULL || inverse == NULL || length == 0u || length > 32u) return false;
    uint32_t seen = 0u, result[32];
    for (size_t i = 0u; i < length; ++i) {
        uint32_t value = permutation[i];
        if (value >= length) return false;
        uint32_t bit = UINT32_C(1) << value;
        if ((seen & bit) != 0u) return false;
        seen |= bit;
        result[value] = (uint32_t)i;
    }
    for (size_t i = 0u; i < length; ++i) inverse[i] = result[i];
    return true;
}
