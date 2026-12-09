# Performance

## ESP32-S3 validation run (2026-12-08)

All 25 enabled Combinera direct test programs passed on ESP32-S3 rev v0.2 at 240 MHz. The image was built using ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The complete validation firmware image was 201,728 bytes and includes ESP-IDF runtime and test harness.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **4151 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `25` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `combinera_cantor_pair_u32` | 165560 | 58 | 43 | 1546 |
| `combinera_cantor_unpair_u32` | 165555 | 3626 | 44 | 5923 |
| `combinera_combination_prev_u32` | 2040 | 143 | 42 | 1434 |
| `combinera_composition_count_u32` | 357 | 336 | 36 | 1751 |
| `combinera_composition_rank_u32` | 6 | 14388 | 48 | 76081 |
| `combinera_composition_unrank_u32` | 9 | 50412 | 49 | 380225 |
| `combinera_cycle_decompose_small_u32` | 46235 | 301 | 47 | 1756 |
| `combinera_cycle_walk_u32` | 33798 | 172 | 40 | 1611 |
| `combinera_derangement_count_u32` | 30 | 106 | 37 | 575 |
| `combinera_hexagonal_number_u32` | 2000009 | 58 | 35 | 1494 |
| `combinera_lcg_step_u32` | 18874369 | 33 | 33 | 1502 |
| `combinera_lfsr24_step` | 83886079 | 32 | 32 | 1467 |
| `combinera_lfsr64_step` | 1000006 | 32 | 32 | 1448 |
| `combinera_lfsr8_step` | 512 | 33 | 33 | 59 |
| `combinera_lfsr_jump_u32` | 131074 | 57483 | 38 | 347273 |
| `combinera_lfsr_reverse_step_u32` | 65538 | 44 | 37 | 1516 |
| `combinera_partition_count_small_u32` | 142 | 19599 | 36 | 59233 |
| `combinera_pentagonal_number_u32` | 2000010 | 65 | 36 | 1500 |
| `combinera_permutation_apply_u32` | 46237 | 200 | 40 | 1690 |
| `combinera_permutation_compose_u32` | 15022 | 653 | 42 | 3292 |
| `combinera_permutation_inverse_u32` | 46239 | 188 | 39 | 1659 |
| `combinera_permute_affine_u32` | 8388610 | 43 | 37 | 1479 |
| `combinera_permute_feistel16` | 327681 | 883 | 883 | 2353 |
| `combinera_permute_feistel32` | 165541 | 886 | 886 | 2539 |
| `combinera_szudzik_pair_u32` | 65544 | 51 | 37 | 1480 |
