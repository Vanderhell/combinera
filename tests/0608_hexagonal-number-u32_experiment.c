#include <combinera/hexagonal_number_u32.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t state = 608u;
static uint32_t rng(void) { state ^= state << 13u; state ^= state >> 17u; state ^= state << 5u; return state; }

static int expected(uint32_t n, uint64_t *value)
{
    const uint64_t a = n;
    const uint64_t b = n == 0u ? 0u : UINT64_C(2) * n - UINT64_C(1);
    if (a != 0u && b > UINT64_MAX / a) return 0;
    *value = a * b;
    return 1;
}

static int check(uint32_t n)
{
    uint64_t out = 123u, value = 0u;
    const int ok = expected(n, &value);
    const int got = combinera_hexagonal_number_u32(n, &out);
    return got == ok && (got ? out == value : out == 123u);
}

int main(void)
{
    uint32_t n, lo = 0u, hi = UINT32_MAX;
    static const uint32_t edges[] = {0u, 1u, 2u, 3u, UINT32_MAX};
    unsigned i;
    for (n = 0u; n <= 1000000u; ++n) if (!check(n)) return 1;
    for (i = 0u; i < sizeof(edges) / sizeof(edges[0]); ++i) if (!check(edges[i])) return 2;
    while (lo + 1u < hi) {
        const uint32_t mid = lo + (hi - lo) / 2u;
        uint64_t value;
        if (expected(mid, &value)) lo = mid; else hi = mid;
    }
    if (!check(lo) || !check(hi)) return 3;
    for (n = 0u; n < 1000000u; ++n) if (!check(rng())) return 4;
    if (combinera_hexagonal_number_u32(0u, NULL)) return 5;
    printf("1,000,001 prefix exhaustive + overflow transition %" PRIu32 "/%" PRIu32 " +1M checked oracle PASS\n", lo, hi);
    return 0;
}
