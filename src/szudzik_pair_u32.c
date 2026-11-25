#include <combinera/szudzik_pair_u32.h>
#include <stddef.h>

bool combinera_szudzik_pair_u32(uint32_t x, uint32_t y, uint32_t *paired)
{
    if (paired == NULL) {
        return false;
    }
    const uint32_t dominant = x >= y ? x : y;
    const uint64_t square = (uint64_t)dominant * dominant;
    const uint64_t offset = x >= y ? (uint64_t)x + y : (uint64_t)x;
    const uint64_t value = square + offset;
    if (value > UINT32_MAX) {
        return false;
    }
    *paired = (uint32_t)value;
    return true;
}
