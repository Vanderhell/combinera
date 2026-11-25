#include <stddef.h>
#include <combinera/partition_count_small_u32.h>

bool combinera_partition_count_small_u32(uint32_t n, uint32_t *count)
{
    if (count == NULL || n > 127u) return false;
    uint32_t ways[128] = {0u};
    ways[0] = 1u;
    for (uint32_t part = 1u; part <= n; ++part) {
        for (uint32_t sum = part; sum <= n; ++sum) {
            ways[sum] += ways[sum - part];
        }
    }
    *count = ways[n];
    return true;
}
