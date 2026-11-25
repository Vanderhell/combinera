#include <combinera/cantor_unpair_u32.h>
#include <stddef.h>

static uint32_t triangular(uint32_t n)
{
    uint32_t a = n;
    uint32_t b = n + 1u;
    if ((a & 1u) == 0u) {
        a /= 2u;
    } else {
        b /= 2u;
    }
    return a * b;
}

bool combinera_cantor_unpair_u32(uint32_t paired, uint32_t *x, uint32_t *y)
{
    if (x == NULL || y == NULL || x == y) {
        return false;
    }
    uint32_t low = 0u;
    uint32_t high = UINT32_C(92682);
    while (high - low > 1u) {
        const uint32_t middle = low + (high - low) / 2u;
        if (triangular(middle) <= paired) {
            low = middle;
        } else {
            high = middle;
        }
    }
    const uint32_t y_value = paired - triangular(low);
    const uint32_t x_value = low - y_value;
    *x = x_value;
    *y = y_value;
    return true;
}
