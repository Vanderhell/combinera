#include <stddef.h>
#include <limits.h>
#include <combinera/composition_count_u32.h>

bool combinera_composition_count_u32(uint32_t total, uint32_t parts, uint32_t *count)
{
    if (count == NULL) return false;
    if (total == 0u && parts == 0u) {
        *count = 1u;
        return true;
    }
    if (parts == 0u || parts > total) {
        *count = 0u;
        return true;
    }

    const uint32_t n = total - 1u;
    uint32_t k = parts - 1u;
    if (k > n - k) k = n - k;
    uint64_t value = 1u;
    for (uint32_t i = 1u; i <= k; ++i) {
        const uint32_t numerator = n - k + i;
        const uint64_t product = value * numerator;
        value = product / i;
        if (value > UINT32_MAX) return false;
    }
    *count = (uint32_t)value;
    return true;
}
