#include <combinera/cantor_pair_u32.h>
#include <stddef.h>

bool combinera_cantor_pair_u32(uint32_t x, uint32_t y, uint32_t *paired)
{
    const uint32_t max_sum = UINT32_C(92681);
    if (paired == NULL || y > max_sum || x > max_sum - y) {
        return false;
    }
    const uint32_t sum = x + y;
    uint32_t a = sum;
    uint32_t b = sum + 1u;
    if ((a & 1u) == 0u) {
        a /= 2u;
    } else {
        b /= 2u;
    }
    const uint32_t triangular = a * b;
    if (y > UINT32_MAX - triangular) {
        return false;
    }
    *paired = triangular + y;
    return true;
}
