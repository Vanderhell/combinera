#include <combinera/permute_feistel16.h>

static uint8_t round_function(uint8_t right, uint8_t key_byte, unsigned round)
{
    static const uint8_t round_constants[4] = {UINT8_C(0x3D),UINT8_C(0xA7),UINT8_C(0x5B),UINT8_C(0xC1)};
    uint8_t value = (uint8_t)(right + key_byte + round_constants[round]);
    value ^= (uint8_t)(value >> 4u);
    value = (uint8_t)(value * UINT8_C(0xB5));
    value ^= (uint8_t)(value >> 3u);
    return value;
}

uint16_t combinera_permute_feistel16(uint16_t value, uint32_t key)
{
    uint8_t left = (uint8_t)(value >> 8u);
    uint8_t right = (uint8_t)value;
    for (unsigned round = 0u; round < 4u; ++round) {
        const uint8_t key_byte = (uint8_t)(key >> (8u * round));
        const uint8_t next_left = right;
        const uint8_t next_right = (uint8_t)(left ^ round_function(right, key_byte, round));
        left = next_left;
        right = next_right;
    }
    return (uint16_t)(((uint16_t)left << 8u) | (uint16_t)right);
}
