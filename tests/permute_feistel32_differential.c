#include <stddef.h>
#include <stdint.h>

#include <combinera/permute_feistel32.h>

static const uint16_t reference_constants[4] = {
    UINT16_C(0x3d2b), UINT16_C(0xa791), UINT16_C(0x5b4d), UINT16_C(0xc1e7)
};

/* Independent reference uses 32-bit intermediates and a rolling key window. */
static uint16_t reference_round(uint16_t right, uint16_t key_part,
                                unsigned round)
{
    uint32_t value = ((uint32_t)right + key_part +
                      reference_constants[round]) & UINT32_C(0xffff);
    value ^= value >> 7u;
    value = (value * UINT32_C(0x9e37)) & UINT32_C(0xffff);
    value ^= value >> 9u;
    return (uint16_t)value;
}

static uint32_t reference_forward(uint32_t value, uint32_t key)
{
    uint16_t left = (uint16_t)(value >> 16u);
    uint16_t right = (uint16_t)value;
    unsigned round;
    for (round = 0u; round < 4u; ++round) {
        const uint16_t key_part = (uint16_t)key;
        const uint16_t old_left = left;
        left = right;
        right = (uint16_t)(old_left ^ reference_round(right, key_part, round));
        key >>= 8u;
    }
    return ((uint32_t)left << 16u) | right;
}

static uint32_t reference_inverse(uint32_t value, uint32_t key)
{
    uint16_t left = (uint16_t)(value >> 16u);
    uint16_t right = (uint16_t)value;
    unsigned round = 4u;
    while (round != 0u) {
        uint32_t key_window = key >> (8u * (round - 1u));
        const uint16_t key_part = (uint16_t)key_window;
        const uint16_t old_left = (uint16_t)(right ^
            reference_round(left, key_part, round - 1u));
        const uint16_t old_right = left;
        left = old_left;
        right = old_right;
        --round;
    }
    return ((uint32_t)left << 16u) | right;
}

static uint32_t next_random(uint32_t *state)
{
    uint32_t value = *state;
    value ^= value << 13u;
    value ^= value >> 17u;
    value ^= value << 5u;
    *state = value;
    return value;
}

static int check_pair(uint32_t value, uint32_t key)
{
    const uint32_t expected = reference_forward(value, key);
    const uint32_t actual = combinera_permute_feistel32(value, key);
    if (actual != expected) return 1;
    if (reference_inverse(actual, key) != value) return 2;
    return 0;
}

int main(void)
{
    static const struct {
        uint32_t value;
        uint32_t key;
        uint32_t expected;
    } known[] = {
        {UINT32_C(0x00000000), UINT32_C(0x00000000), UINT32_C(0xfe6e906a)},
        {UINT32_MAX, UINT32_C(0x00000000), UINT32_C(0x6969f3c7)},
        {UINT32_C(0x00000000), UINT32_MAX, UINT32_C(0xe60b16c9)},
        {UINT32_C(0x12345678), UINT32_C(0x12345678), UINT32_C(0xff7f3a5b)},
        {UINT32_C(0xdeadbeef), UINT32_C(0x31415926), UINT32_C(0x7542d77b)}
    };
    uint32_t state = UINT32_C(0x157fe132);
    uint32_t value;
    size_t i;

    for (i = 0u; i < sizeof(known) / sizeof(known[0]); ++i) {
        if (combinera_permute_feistel32(known[i].value, known[i].key) !=
            known[i].expected) return 10;
    }

    for (value = 0u; value <= UINT32_C(0xffff); ++value) {
        if (check_pair(value, 0u) != 0) return 20;
    }

    for (i = 0u; i < UINT32_C(100000); ++i) {
        const uint32_t input = next_random(&state);
        const uint32_t key = next_random(&state);
        if (check_pair(input, key) != 0) return 30;
    }
    return 0;
}
