#include <combinera/permute_feistel32.h>

static uint16_t round_function(uint16_t right, uint16_t key_part, unsigned round)
{
    static const uint16_t round_constants[4] = {UINT16_C(0x3D2B),UINT16_C(0xA791),UINT16_C(0x5B4D),UINT16_C(0xC1E7)};
    uint16_t value = (uint16_t)(right + key_part + round_constants[round]);
    value ^= (uint16_t)(value >> 7u);
    value = (uint16_t)((uint32_t)value * UINT32_C(0x9E37));
    value ^= (uint16_t)(value >> 9u);
    return value;
}

uint32_t combinera_permute_feistel32(uint32_t value, uint32_t key)
{
    uint16_t left = (uint16_t)(value >> 16u);
    uint16_t right = (uint16_t)value;
    for (unsigned round = 0u; round < 4u; ++round) {
        const uint16_t key_part = (uint16_t)(key >> (8u * round));
        const uint16_t next_left = right;
        const uint16_t next_right = (uint16_t)(left ^ round_function(right, key_part, round));
        left = next_left;
        right = next_right;
    }
    return ((uint32_t)left << 16u) | (uint32_t)right;
}
