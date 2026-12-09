#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
static const hw_test_case tests[] = {
  { "0118_cantor-pair-u32_test_basic", invoke_0 },
  { "0120_szudzik-pair-u32_test_basic", invoke_1 },
  { "0141_lfsr8-step_test_exhaustive", invoke_2 },
  { "0142_lfsr24-step_test_exhaustive", invoke_3 },
  { "0143_lfsr64-step_test_basic", invoke_4 },
  { "0144_lfsr-jump-u32_test_basic", invoke_5 },
  { "0145_lfsr-reverse-step-u32_test_exhaustive", invoke_6 },
  { "0152_lcg-step-u32_test_exhaustive", invoke_7 },
  { "0154_permute-affine-u32_test_exhaustive", invoke_8 },
  { "0156_permute-feistel16_test_exhaustive", invoke_9 },
  { "0159_cycle-walk-u32_test_exhaustive", invoke_10 },
  { "0607_pentagonal-number-u32_experiment", invoke_11 },
  { "0608_hexagonal-number-u32_experiment", invoke_12 },
  { "0625_composition-count-u32_experiment", invoke_13 },
  { "0626_composition-rank-u32_experiment", invoke_14 },
  { "0627_composition-unrank-u32_experiment", invoke_15 },
  { "0628_partition-count-small-u32_experiment", invoke_16 },
  { "0630_permutation-inverse-u32_experiment", invoke_17 },
  { "0631_permutation-compose-u32_experiment", invoke_18 },
  { "0632_permutation-apply-u32_experiment", invoke_19 },
  { "0633_cycle-decompose-small-u32_experiment", invoke_20 },
  { "0634_derangement-count-u32_experiment", invoke_21 },
  { "0635_combination-prev-u32_experiment", invoke_22 },
  { "cantor_unpair_differential", invoke_23 },
  { "permute_feistel32_differential", invoke_24 },
};
void app_main(void) {
  unsigned passed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  for (unsigned i=0u; i<total; ++i) {
    printf("HW_RUNNING|index=%u|test=%s\n",i+1u,tests[i].name);
    fflush(stdout);
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u\n",i+1u); fflush(stdout); }
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
  if (passed==total) printf("COMBINERA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("_HW_FAIL|passed=%u/%u\n",passed,total);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
