# Combinera API Reference

## Scope

This index lists the installed public function declarations. Signatures and any adjacent header comments come from the current headers. Where the public header does not describe ranges, invalid inputs, output preservation, or aliasing, that contract remains to be documented after implementation/oracle review; it must not be inferred from the function name.

**Callable public APIs: 25.** All public functions use the `combinera_` namespace.

## Functions

### `combinera_cantor_pair_u32`

- Header: `include/combinera/cantor_pair_u32.h`
- Declaration: `bool combinera_cantor_pair_u32(uint32_t x, uint32_t y, uint32_t *paired);`
- Contract: Encodes `(x, y)` using the Cantor pairing value `((x+y)(x+y+1))/2 + y`. Returns false for a null output or when the encoded value is not representable as `uint32_t`; output is unchanged on failure. The implementation rejects sums above 92,681 before forming the widened triangular value.
- Test-source inventory: direct call located in 5 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_cantor_unpair_u32`

- Header: `include/combinera/cantor_unpair_u32.h`
- Declaration: `bool combinera_cantor_unpair_u32(uint32_t paired, uint32_t *x, uint32_t *y);`
- Contract: Decodes any `uint32_t` Cantor code into its unique nonnegative `(x, y)` pair. Both outputs must be nonnull and distinct; invalid pointers return false without writing either output. The function uses a bounded integer binary search and supports the complete uint32 code domain.
- Test-source inventory: direct call located in the maintained `../tests/cantor_unpair_differential.c` and preserved `../tests/oracle/legacy_modules/0119_cantor-unpair-u32/tests/test_basic.c`; this does not establish oracle independence or semantic completeness.

### `combinera_combination_prev_u32`

- Header: `include/combinera/combination_prev_u32.h`
- Declaration: `bool combinera_combination_prev_u32(uint32_t *values,size_t k,uint32_t universe);`
- Header description: Previous combination in lexicographic order, values in [0,universe), 1<=k<=universe<=32.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_composition_count_u32`

- Header: `include/combinera/composition_count_u32.h`
- Declaration: `bool combinera_composition_count_u32(uint32_t total, uint32_t parts, uint32_t *count);`
- Header description: Count ordered positive-part compositions; (0,0) is the empty composition.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_composition_rank_u32`

- Header: `include/combinera/composition_rank_u32.h`
- Declaration: `bool combinera_composition_rank_u32(uint32_t total, const uint32_t *parts, uint32_t part_count, uint32_t *rank);`
- Header description: Rank a positive composition by the colex rank of its separator positions.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_composition_unrank_u32`

- Header: `include/combinera/composition_unrank_u32.h`
- Declaration: `bool combinera_composition_unrank_u32(uint32_t total, uint32_t part_count, uint32_t rank, uint32_t *parts, size_t capacity);`
- Header description: Decode a colex rank into an ordered positive composition.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_cycle_decompose_small_u32`

- Header: `include/combinera/cycle_decompose_small_u32.h`
- Declaration: `bool combinera_cycle_decompose_small_u32(const uint32_t *permutation,size_t length,uint8_t *cycle_of,uint8_t *cycle_count);`
- Header description: Label each permutation element by its cycle; labels follow first unseen index. n=1..32.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_cycle_walk_u32`

- Header: `include/combinera/cycle_walk_u32.h`
- Declaration: `bool combinera_cycle_walk_u32(uint32_t input, uint32_t limit, uint32_t max_steps, combinera_permute_u32_fn permute, void *context, uint32_t *output);`
- Header description: Bounded cycle walking over [0, limit); callback must be a permutation.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_derangement_count_u32`

- Header: `include/combinera/derangement_count_u32.h`
- Declaration: `bool combinera_derangement_count_u32(uint32_t n,uint32_t *count);`
- Header description: Exact number of derangements of n objects; supported n=0..13.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_hexagonal_number_u32`

- Header: `include/combinera/hexagonal_number_u32.h`
- Declaration: `bool combinera_hexagonal_number_u32(uint32_t n, uint64_t *value);`
- Header description: Store n*(2*n-1) exactly in uint64; false on overflow/null.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_lcg_step_u32`

- Header: `include/combinera/lcg_step_u32.h`
- Declaration: `uint32_t combinera_lcg_step_u32(uint32_t state, uint32_t multiplier, uint32_t increment);`
- Header description: Compute one LCG transition: multiplier * state + increment modulo 2^32.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_lfsr24_step`

- Header: `include/combinera/lfsr24_step.h`
- Declaration: `uint32_t combinera_lfsr24_step(uint32_t state);`
- Header description: One right-shift Galois LFSR step using maximal-length 24-bit mask 0x80000D. Only the low 24 input bits are state; upper bits are discarded.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_lfsr64_step`

- Header: `include/combinera/lfsr64_step.h`
- Declaration: `uint64_t combinera_lfsr64_step(uint64_t state);`
- Header description: One right-shift Galois LFSR step using maximal-length 64-bit mask 0x800000000000000D.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_lfsr8_step`

- Header: `include/combinera/lfsr8_step.h`
- Declaration: `uint8_t combinera_lfsr8_step(uint8_t state);`
- Header description: One right-shift Galois LFSR step using maximal-length feedback mask 0xB8.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_lfsr_jump_u32`

- Header: `include/combinera/lfsr_jump_u32.h`
- Declaration: `uint32_t combinera_lfsr_jump_u32(uint32_t state, uint32_t feedback_mask, uint32_t steps);`
- Header description: Apply `steps` iterations of the right-shift Galois LFSR transition (state >> 1) ^ (state & 1 ? feedback_mask : 0).
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_lfsr_reverse_step_u32`

- Header: `include/combinera/lfsr_reverse_step_u32.h`
- Declaration: `bool combinera_lfsr_reverse_step_u32(uint32_t state, uint32_t feedback_mask, uint32_t *previous);`
- Header description: Reverse one right-shift Galois step. Returns false when feedback_mask's high bit is clear (transition is not invertible) or previous is null.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_partition_count_small_u32`

- Header: `include/combinera/partition_count_small_u32.h`
- Declaration: `bool combinera_partition_count_small_u32(uint32_t n, uint32_t *count);`
- Header description: Return p(n), the number of unordered positive integer partitions, for n<=127.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_pentagonal_number_u32`

- Header: `include/combinera/pentagonal_number_u32.h`
- Declaration: `bool combinera_pentagonal_number_u32(uint32_t n, uint64_t *value);`
- Header description: Store n*(3*n-1)/2 exactly in uint64; false on output overflow/null.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_permutation_apply_u32`

- Header: `include/combinera/permutation_apply_u32.h`
- Declaration: `bool combinera_permutation_apply_u32(const uint32_t *values,const uint32_t *permutation,size_t length,uint32_t *result);`
- Header description: Gather values in permutation order: result[i] = values[permutation[i]], n=1..32.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_permutation_compose_u32`

- Header: `include/combinera/permutation_compose_u32.h`
- Declaration: `bool combinera_permutation_compose_u32(const uint32_t *first, const uint32_t *second, size_t length, uint32_t *result);`
- Header description: Compute result = first after second: result[i] = first[second[i]], length 1..32.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_permutation_inverse_u32`

- Header: `include/combinera/permutation_inverse_u32.h`
- Declaration: `bool combinera_permutation_inverse_u32(const uint32_t *permutation, size_t length, uint32_t *inverse);`
- Header description: Validate and invert a permutation of [0,length), with length 1..32.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_permute_affine_u32`

- Header: `include/combinera/permute_affine_u32.h`
- Declaration: `bool combinera_permute_affine_u32(uint32_t value, uint32_t multiplier, uint32_t increment, uint32_t *permuted);`
- Header description: Apply value -> multiplier*value + increment modulo 2^32. A multiplier must be odd for this map to be a permutation. Failure preserves output.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_permute_feistel16`

- Header: `include/combinera/permute_feistel16.h`
- Declaration: `uint16_t combinera_permute_feistel16(uint16_t value, uint32_t key);`
- Header description: Four-round keyed 16-bit Feistel permutation; not a cipher.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.

### `combinera_permute_feistel32`

- Header: `include/combinera/permute_feistel32.h`
- Declaration: `uint32_t combinera_permute_feistel32(uint32_t value, uint32_t key);`
- Header description: Four-round keyed 32-bit Feistel permutation; not a cipher.
- Direct test: `tests/permute_feistel32_differential.c` checks five independent known-answer vectors, all 65,536 low-16-bit inputs with key zero, and 100,000 fixed-seed full-width value/key pairs against a separately written 32-bit-intermediate reference and reverse-round inverse. This is not exhaustive over the 32-bit domain.

### `combinera_szudzik_pair_u32`

- Header: `include/combinera/szudzik_pair_u32.h`
- Declaration: `bool combinera_szudzik_pair_u32(uint32_t x, uint32_t y, uint32_t *paired);`
- Contract: Encodes `(x, y)` using the Szudzik pairing formula: `max(x,y)^2 + (x >= y ? x+y : x)`. Returns false for a null output or if the encoded value exceeds `UINT32_MAX`; output is unchanged on failure. The square and sum are computed in uint64.
- Test-source inventory: direct call located in 3 retained source file(s); this does not establish oracle independence or semantic completeness.
