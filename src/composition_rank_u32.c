#include <stddef.h>
#include <combinera/composition_rank_u32.h>

static uint32_t gcd_u32(uint32_t a, uint32_t b)
{
    while (b != 0u) {
        uint32_t remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

static uint64_t choose_capped(uint32_t n, uint32_t k)
{
    const uint64_t limit = UINT64_C(1) << 32u;
    if (k > n) return 0u;
    if (k > n - k) k = n - k;
    uint64_t value = 1u;
    for (uint32_t i = 1u; i <= k; ++i) {
        uint32_t numerator = n - k + i;
        uint32_t denominator = i;
        uint32_t common = gcd_u32(numerator, denominator);
        numerator /= common;
        denominator /= common;
        value /= denominator;
        if (value > limit / numerator) return limit + 1u;
        value *= numerator;
        if (value > limit) return limit + 1u;
    }
    return value;
}

bool combinera_composition_rank_u32(uint32_t total, const uint32_t *parts,
                             uint32_t part_count, uint32_t *rank)
{
    if (rank == NULL || part_count > 32u) return false;
    if (total == 0u && part_count == 0u) {
        *rank = 0u;
        return true;
    }
    if (part_count == 0u || part_count > total || parts == NULL) return false;

    const uint64_t rank_space = choose_capped(total - 1u, part_count - 1u);
    if (rank_space > (UINT64_C(1) << 32u)) return false;

    uint64_t sum = 0u;
    for (uint32_t i = 0u; i < part_count; ++i) {
        if (parts[i] == 0u) return false;
        sum += parts[i];
        if (sum > total) return false;
    }
    if (sum != total) return false;

    uint64_t result = 0u;
    uint64_t prefix = 0u;
    for (uint32_t i = 0u; i + 1u < part_count; ++i) {
        prefix += parts[i];
        result += choose_capped((uint32_t)(prefix - 1u), i + 1u);
    }
    if (result >= rank_space) return false;
    *rank = (uint32_t)result;
    return true;
}
