#include <combinera/cycle_walk_u32.h>
bool combinera_cycle_walk_u32(uint32_t input, uint32_t limit, uint32_t max_steps,
                       combinera_permute_u32_fn permute, void *context,
                       uint32_t *output)
{
    uint32_t value = input;
    uint32_t step;
    if (output == 0 || permute == 0 || limit == 0u || max_steps == 0u || input >= limit) return false;
    for (step = 0u; step < max_steps; ++step) {
        value = permute(value, context);
        if (value < limit) { *output = value; return true; }
    }
    return false;
}
