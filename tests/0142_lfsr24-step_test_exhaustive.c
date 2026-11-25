#include <combinera/lfsr24_step.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
#define STATES (UINT32_C(1) << 24)

static uint32_t oracle(uint32_t state)
{
    state &= UINT32_C(0x00FFFFFF);
    return (state >> 1u) ^ ((state & 1u) != 0u ? UINT32_C(0x0080000D) : 0u);
}

int main(void)
{
    uint32_t state;
    uint32_t tortoise;
    uint32_t hare;
    uint32_t cycle_length;
    uint32_t cycle_prefix;

    for (state = 0u; state < STATES; ++state)
        CHECK(combinera_lfsr24_step(state) == oracle(state));
    CHECK(combinera_lfsr24_step(UINT32_C(0xAB000001)) == combinera_lfsr24_step(1u));

    /* Floyd's cycle finder verifies the full nonzero period without a 2 MiB
       visited-state bitmap, so this exhaustive property also fits embedded RAM. */
    tortoise = combinera_lfsr24_step(1u);
    hare = combinera_lfsr24_step(combinera_lfsr24_step(1u));
    while (tortoise != hare) {
        tortoise = combinera_lfsr24_step(tortoise);
        hare = combinera_lfsr24_step(combinera_lfsr24_step(hare));
    }
    cycle_prefix = 0u;
    tortoise = 1u;
    while (tortoise != hare) {
        tortoise = combinera_lfsr24_step(tortoise);
        hare = combinera_lfsr24_step(hare);
        ++cycle_prefix;
    }
    CHECK(cycle_prefix == 0u);
    cycle_length = 1u;
    hare = combinera_lfsr24_step(tortoise);
    while (tortoise != hare) {
        hare = combinera_lfsr24_step(hare);
        ++cycle_length;
    }
    CHECK(cycle_length == STATES - 1u);
    CHECK(combinera_lfsr24_step(0u) == 0u);
    return 0;
}
