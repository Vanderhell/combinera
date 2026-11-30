#include <stddef.h>
#include <stdint.h>

#include <combinera/cantor_pair_u32.h>
#include <combinera/cantor_unpair_u32.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

/* Restoring binary square root, used to derive the diagonal from 8*z+1.
 * This oracle does not search the production implementation's triangular
 * number interval. */
static uint64_t isqrt_u64(uint64_t value)
{
    uint64_t root = 0u;
    uint64_t bit = UINT64_C(1) << 62;
    while (bit > value) bit >>= 2;
    while (bit != 0u) {
        if (value >= root + bit) {
            value -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    return root;
}

static void unpair_reference(uint32_t paired, uint32_t *x, uint32_t *y)
{
    const uint64_t discriminant = UINT64_C(8) * paired + UINT64_C(1);
    const uint64_t diagonal = (isqrt_u64(discriminant) - UINT64_C(1)) / UINT64_C(2);
    const uint64_t triangular = diagonal * (diagonal + UINT64_C(1)) / UINT64_C(2);
    *y = (uint32_t)((uint64_t)paired - triangular);
    *x = (uint32_t)(diagonal - *y);
}

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

static int check_value(uint32_t paired)
{
    uint32_t expected_x, expected_y;
    uint32_t actual_x = UINT32_MAX, actual_y = UINT32_MAX;
    uint32_t round_trip = UINT32_MAX;
    unpair_reference(paired, &expected_x, &expected_y);
    CHECK(combinera_cantor_unpair_u32(paired, &actual_x, &actual_y));
    CHECK(actual_x == expected_x && actual_y == expected_y);
    CHECK(combinera_cantor_pair_u32(actual_x, actual_y, &round_trip));
    CHECK(round_trip == paired);
    return 0;
}

int main(void)
{
    static const uint32_t edges[] = {
        0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u,
        UINT32_C(65534), UINT32_C(65535), UINT32_C(65536),
        UINT32_C(0x7fffffff), UINT32_C(0xfffffffe), UINT32_MAX
    };
    uint32_t state = UINT32_C(0x2d9a74c1);
    uint32_t n;
    size_t i;
    for (i = 0u; i < sizeof(edges) / sizeof(edges[0]); ++i)
        CHECK(check_value(edges[i]) == 0);
    for (n = 0u; n < UINT32_C(65536); ++n)
        CHECK(check_value(n) == 0);
    for (n = 0u; n < UINT32_C(100000); ++n)
        CHECK(check_value(next_u32(&state)) == 0);

    {
        uint32_t x = UINT32_C(0x12345678), y = UINT32_C(0x87654321);
        CHECK(!combinera_cantor_unpair_u32(17u, NULL, &y));
        CHECK(y == UINT32_C(0x87654321));
        CHECK(!combinera_cantor_unpair_u32(17u, &x, NULL));
        CHECK(x == UINT32_C(0x12345678));
        CHECK(!combinera_cantor_unpair_u32(17u, &x, &x));
        CHECK(x == UINT32_C(0x12345678));
    }
    return 0;
}
