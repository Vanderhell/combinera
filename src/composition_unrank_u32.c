#include <stddef.h>
#include <combinera/composition_unrank_u32.h>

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

bool combinera_composition_unrank_u32(uint32_t total, uint32_t part_count,
                               uint32_t rank, uint32_t *parts,
                               size_t capacity)
{
    if (part_count > 32u || (part_count != 0u &&
        (parts == NULL || capacity < part_count))) return false;
    if (total == 0u && part_count == 0u) return rank == 0u;
    if (part_count == 0u || part_count > total) return false;

    const uint64_t rank_space = choose_capped(total - 1u, part_count - 1u);
    if (rank_space > (UINT64_C(1) << 32u) || rank >= rank_space) return false;
    if (part_count == 1u) {
        parts[0] = total;
        return true;
    }

    uint32_t separators[31];
    uint32_t remaining = rank;
    uint32_t position_limit = total - 2u;
    for (uint32_t ordinal = part_count - 1u; ordinal > 0u; --ordinal) {
        uint32_t low = ordinal - 1u;
        uint32_t high = position_limit;
        while (low < high) {
            const uint32_t middle = low + (high - low + 1u) / 2u;
            if (choose_capped(middle, ordinal) <= remaining) low = middle;
            else high = middle - 1u;
        }
        const uint32_t position = low;
        const uint32_t term = (uint32_t)choose_capped(position, ordinal);
        separators[ordinal - 1u] = position;
        remaining -= term;
        if (ordinal > 1u) position_limit = position - 1u;
    }
    if (remaining != 0u) return false;

    parts[0] = separators[0] + 1u;
    for (uint32_t i = 1u; i + 1u < part_count; ++i) {
        parts[i] = separators[i] - separators[i - 1u];
    }
    parts[part_count - 1u] = (total - 1u) - separators[part_count - 2u];
    return true;
}
