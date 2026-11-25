#include <combinera/lfsr_jump_u32.h>

static uint32_t matrix_times(const uint32_t matrix[32], uint32_t vector)
{
    uint32_t result = 0u;
    unsigned index = 0u;
    while (vector != 0u) {
        if ((vector & 1u) != 0u) result ^= matrix[index];
        vector >>= 1u;
        ++index;
    }
    return result;
}

static void matrix_square(uint32_t square[32], const uint32_t matrix[32])
{
    for (unsigned bit = 0u; bit < 32u; ++bit) square[bit] = matrix_times(matrix, matrix[bit]);
}

uint32_t combinera_lfsr_jump_u32(uint32_t state, uint32_t feedback_mask, uint32_t steps)
{
    if (steps == 0u) return state;
    if (steps <= 16u) {
        do {
            state = (state >> 1u) ^ ((state & 1u) != 0u ? feedback_mask : 0u);
            --steps;
        } while (steps != 0u);
        return state;
    }
    uint32_t power[32];
    uint32_t square[32];
    for (unsigned bit = 0u; bit < 32u; ++bit) {
        const uint32_t basis = UINT32_C(1) << bit;
        power[bit] = (basis >> 1u) ^ ((basis & 1u) != 0u ? feedback_mask : 0u);
    }
    while (steps != 0u) {
        if ((steps & 1u) != 0u) state = matrix_times(power, state);
        steps >>= 1u;
        if (steps != 0u) {
            matrix_square(square, power);
            for (unsigned bit = 0u; bit < 32u; ++bit) power[bit] = square[bit];
        }
    }
    return state;
}
