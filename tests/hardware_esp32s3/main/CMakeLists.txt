set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/0118_cantor-pair-u32_test_basic.c"
"${ROOT}/tests/0120_szudzik-pair-u32_test_basic.c"
"${ROOT}/tests/0141_lfsr8-step_test_exhaustive.c"
"${ROOT}/tests/0142_lfsr24-step_test_exhaustive.c"
"${ROOT}/tests/0143_lfsr64-step_test_basic.c"
"${ROOT}/tests/0144_lfsr-jump-u32_test_basic.c"
"${ROOT}/tests/0145_lfsr-reverse-step-u32_test_exhaustive.c"
"${ROOT}/tests/0152_lcg-step-u32_test_exhaustive.c"
"${ROOT}/tests/0154_permute-affine-u32_test_exhaustive.c"
"${ROOT}/tests/0156_permute-feistel16_test_exhaustive.c"
"${ROOT}/tests/0159_cycle-walk-u32_test_exhaustive.c"
"${ROOT}/tests/0607_pentagonal-number-u32_experiment.c"
"${ROOT}/tests/0608_hexagonal-number-u32_experiment.c"
"${ROOT}/tests/0625_composition-count-u32_experiment.c"
"${ROOT}/tests/0626_composition-rank-u32_experiment.c"
"${ROOT}/tests/0627_composition-unrank-u32_experiment.c"
"${ROOT}/tests/0628_partition-count-small-u32_experiment.c"
"${ROOT}/tests/0630_permutation-inverse-u32_experiment.c"
"${ROOT}/tests/0631_permutation-compose-u32_experiment.c"
"${ROOT}/tests/0632_permutation-apply-u32_experiment.c"
"${ROOT}/tests/0633_cycle-decompose-small-u32_experiment.c"
"${ROOT}/tests/0634_derangement-count-u32_experiment.c"
"${ROOT}/tests/0635_combination-prev-u32_experiment.c"
"${ROOT}/tests/cantor_unpair_differential.c"
"${ROOT}/tests/permute_feistel32_differential.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/cantor_pair_u32.c"
"${ROOT}/src/cantor_unpair_u32.c"
"${ROOT}/src/combination_prev_u32.c"
"${ROOT}/src/composition_count_u32.c"
"${ROOT}/src/composition_rank_u32.c"
"${ROOT}/src/composition_unrank_u32.c"
"${ROOT}/src/cycle_decompose_small_u32.c"
"${ROOT}/src/cycle_walk_u32.c"
"${ROOT}/src/derangement_count_u32.c"
"${ROOT}/src/hexagonal_number_u32.c"
"${ROOT}/src/lcg_step_u32.c"
"${ROOT}/src/lfsr_jump_u32.c"
"${ROOT}/src/lfsr_reverse_step_u32.c"
"${ROOT}/src/lfsr24_step.c"
"${ROOT}/src/lfsr64_step.c"
"${ROOT}/src/lfsr8_step.c"
"${ROOT}/src/partition_count_small_u32.c"
"${ROOT}/src/pentagonal_number_u32.c"
"${ROOT}/src/permutation_apply_u32.c"
"${ROOT}/src/permutation_compose_u32.c"
"${ROOT}/src/permutation_inverse_u32.c"
"${ROOT}/src/permute_affine_u32.c"
"${ROOT}/src/permute_feistel16.c"
"${ROOT}/src/permute_feistel32.c"
"${ROOT}/src/szudzik_pair_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/0118_cantor-pair-u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/0120_szudzik-pair-u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/0141_lfsr8-step_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/0142_lfsr24-step_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/0143_lfsr64-step_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/0144_lfsr-jump-u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/0145_lfsr-reverse-step-u32_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/0152_lcg-step-u32_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/0154_permute-affine-u32_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/0156_permute-feistel16_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/0159_cycle-walk-u32_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_10;COMBINERA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/0607_pentagonal-number-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/0608_hexagonal-number-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/0625_composition-count-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/0626_composition-rank-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/0627_composition-unrank-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/0628_partition-count-small-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/0630_permutation-inverse-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/0631_permutation-compose-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/0632_permutation-apply-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/0633_cycle-decompose-small-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/0634_derangement-count-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/0635_combination-prev-u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/cantor_unpair_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/permute_feistel32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
