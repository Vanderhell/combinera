# Combinera API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **25**. Candidate source packages assigned: **25**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_cantor_pair_u32`

- Header: `include/pc_cantor_pair_u32.h`
- Declaration: `bool pc_cantor_pair_u32(uint32_t x, uint32_t y, uint32_t *paired);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0118_cantor-pair-u32_pc_cantor_pair_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cantor_unpair_u32`

- Header: `include/pc_cantor_unpair_u32.h`
- Declaration: `bool pc_cantor_unpair_u32(uint32_t paired, uint32_t *x, uint32_t *y);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0119_cantor-unpair-u32_pc_cantor_unpair_u32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_combination_prev_u32`

- Header: `include/pc_combination_prev_u32.h`
- Declaration: `bool pc_combination_prev_u32(uint32_t *values,size_t k,uint32_t universe);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0635_combination-prev-u32_pc_combination_prev_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_composition_count_u32`

- Header: `include/pc_composition_count_u32.h`
- Declaration: `bool pc_composition_count_u32(uint32_t total, uint32_t parts, uint32_t *count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0625_composition-count-u32_pc_composition_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_composition_rank_u32`

- Header: `include/pc_composition_rank_u32.h`
- Declaration: `bool pc_composition_rank_u32(uint32_t total, const uint32_t *parts, uint32_t part_count, uint32_t *rank);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0626_composition-rank-u32_pc_composition_rank_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_composition_unrank_u32`

- Header: `include/pc_composition_unrank_u32.h`
- Declaration: `bool pc_composition_unrank_u32(uint32_t total, uint32_t part_count, uint32_t rank, uint32_t *parts, size_t capacity);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0627_composition-unrank-u32_pc_composition_unrank_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cycle_decompose_small_u32`

- Header: `include/pc_cycle_decompose_small_u32.h`
- Declaration: `bool pc_cycle_decompose_small_u32(const uint32_t *permutation,size_t length,uint8_t *cycle_of,uint8_t *cycle_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0633_cycle-decompose-small-u32_pc_cycle_decompose_small_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cycle_walk_u32`

- Header: `include/pc_cycle_walk_u32.h`
- Declaration: `bool pc_cycle_walk_u32(uint32_t input, uint32_t limit, uint32_t max_steps, pc_permute_u32_fn permute, void *context, uint32_t *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0159_cycle-walk-u32_pc_cycle_walk_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_derangement_count_u32`

- Header: `include/pc_derangement_count_u32.h`
- Declaration: `bool pc_derangement_count_u32(uint32_t n,uint32_t *count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0634_derangement-count-u32_pc_derangement_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hexagonal_number_u32`

- Header: `include/pc_hexagonal_number_u32.h`
- Declaration: `bool pc_hexagonal_number_u32(uint32_t n, uint64_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0608_hexagonal-number-u32_pc_hexagonal_number_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lcg_step_u32`

- Header: `include/pc_lcg_step_u32.h`
- Declaration: `uint32_t pc_lcg_step_u32(uint32_t state, uint32_t multiplier, uint32_t increment);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0152_lcg-step-u32_pc_lcg_step_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lfsr24_step`

- Header: `include/pc_lfsr24_step.h`
- Declaration: `uint32_t pc_lfsr24_step(uint32_t state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0142_lfsr24-step_pc_lfsr24_step.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lfsr64_step`

- Header: `include/pc_lfsr64_step.h`
- Declaration: `uint64_t pc_lfsr64_step(uint64_t state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0143_lfsr64-step_pc_lfsr64_step.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lfsr8_step`

- Header: `include/pc_lfsr8_step.h`
- Declaration: `uint8_t pc_lfsr8_step(uint8_t state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0141_lfsr8-step_pc_lfsr8_step.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lfsr_jump_u32`

- Header: `include/pc_lfsr_jump_u32.h`
- Declaration: `uint32_t pc_lfsr_jump_u32(uint32_t state, uint32_t feedback_mask, uint32_t steps);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0144_lfsr-jump-u32_pc_lfsr_jump_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lfsr_reverse_step_u32`

- Header: `include/pc_lfsr_reverse_step_u32.h`
- Declaration: `bool pc_lfsr_reverse_step_u32(uint32_t state, uint32_t feedback_mask, uint32_t *previous);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0145_lfsr-reverse-step-u32_pc_lfsr_reverse_step_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_partition_count_small_u32`

- Header: `include/pc_partition_count_small_u32.h`
- Declaration: `bool pc_partition_count_small_u32(uint32_t n, uint32_t *count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0628_partition-count-small-u32_pc_partition_count_small_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pentagonal_number_u32`

- Header: `include/pc_pentagonal_number_u32.h`
- Declaration: `bool pc_pentagonal_number_u32(uint32_t n, uint64_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0607_pentagonal-number-u32_pc_pentagonal_number_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permutation_apply_u32`

- Header: `include/pc_permutation_apply_u32.h`
- Declaration: `bool pc_permutation_apply_u32(const uint32_t *values,const uint32_t *permutation,size_t length,uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0632_permutation-apply-u32_pc_permutation_apply_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permutation_compose_u32`

- Header: `include/pc_permutation_compose_u32.h`
- Declaration: `bool pc_permutation_compose_u32(const uint32_t *first, const uint32_t *second, size_t length, uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0631_permutation-compose-u32_pc_permutation_compose_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permutation_inverse_u32`

- Header: `include/pc_permutation_inverse_u32.h`
- Declaration: `bool pc_permutation_inverse_u32(const uint32_t *permutation, size_t length, uint32_t *inverse);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0630_permutation-inverse-u32_pc_permutation_inverse_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permute_affine_u32`

- Header: `include/pc_permute_affine_u32.h`
- Declaration: `bool pc_permute_affine_u32(uint32_t value, uint32_t multiplier, uint32_t increment, uint32_t *permuted);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0154_permute-affine-u32_pc_permute_affine_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permute_feistel16`

- Header: `include/pc_permute_feistel16.h`
- Declaration: `uint16_t pc_permute_feistel16(uint16_t value, uint32_t key);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0156_permute-feistel16_pc_permute_feistel16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_permute_feistel32`

- Header: `include/pc_permute_feistel32.h`
- Declaration: `uint32_t pc_permute_feistel32(uint32_t value, uint32_t key);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0157_permute-feistel32_pc_permute_feistel32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_szudzik_pair_u32`

- Header: `include/pc_szudzik_pair_u32.h`
- Declaration: `bool pc_szudzik_pair_u32(uint32_t x, uint32_t y, uint32_t *paired);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0120_szudzik-pair-u32_pc_szudzik_pair_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.
