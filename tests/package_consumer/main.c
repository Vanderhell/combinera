#include <combinera/cantor_pair_u32.h>
#include <stdint.h>

int main(void)
{
    uint32_t paired = 0u;
    return combinera_cantor_pair_u32(1u, 2u, &paired) && paired == 8u ? 0 : 1;
}
