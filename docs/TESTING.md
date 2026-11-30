# Testing Combinera

## Strict C99 test build

```sh
cmake -S . -B build -DCOMBINERA_BUILD_TESTS=ON -DCOMBINERA_BUILD_ARCHIVED_MODULE_TESTS=ON -DCOMBINERA_BUILD_MODULE_SOURCE_CHECKS=ON -DCOMBINERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build -C Debug --output-on-failure
```

Repeat in a separate build directory with `-DCMAKE_BUILD_TYPE=Release`. Test targets explicitly undefine `NDEBUG`, so checks remain active in Release. Optional `__int128` oracle tests are enabled when the compiler supports them; the extension is isolated to tests and not used by production sources.

## Results

Current maintained-test revision (2026-11-30): GCC 16.1.0, Windows x64, Ninja,
strict C99, Debug and Release with preserved tests and module sources enabled:
**75/75 CTest PASS** in each configuration. `cantor_unpair_differential`
checks 65,536 low-domain values and 100,000 fixed-seed uint32 values against
an integer-square-root reference, then checks pair/unpair round trips and
invalid/null/aliased output behavior. The exact uint32 maximum is included.
Clang 22.1.8 Windows GNU-target UBSan trap instrumentation for this test and
the pair/unpair implementation units compiled and executed successfully.
This is targeted UB instrumentation, not a whole-library sanitizer run. ASan
was not run because the GNU-target runtime is unavailable; the installed
MinGW GCC also lacks `libubsan`.

The 25 original module snapshots (99 files) are preserved under
`tests/oracle/legacy_modules/`; optional CMake module-source and oracle-test
checks read from this test-only tree.

Post-relocation checks executed 2026-11-30:

- GCC 16.1.0, strict warnings, Debug and Release: **74/74 CTest PASS** each
  on the current revision, including the 32-bit Feistel differential test.
- Clang 22.1.8 Windows GNU, strict warnings and `__int128` reference tests,
  Debug and Release: **73/73 CTest PASS** on the previous test revision; the
  new Feistel test has not yet been run with Clang.
- MSVC 19.42.34444, Debug and Release: **69/69 CTest PASS** on the previous
  test revision; the new Feistel test has not yet been run with MSVC. Four
  compiler-extension oracle tests requiring `__int128` are excluded on MSVC.
- The optional 25-source `combinera_module_sources` target builds with GCC,
  Clang, and MSVC.

- GCC 16.1.0, Windows x64, Ninja, Debug/Release, strict warnings: **74/74 CTest PASS** after the current test addition.
- Clang 22.1.8 Windows GNU, Debug/Release, strict warnings and int128 oracles: **73/73 CTest PASS** after relocation (2026-11-30).
- MSVC 19.42.34444 Debug/Release: **69/69 CTest PASS** after relocation (2026-11-30); four int128-only tests are unavailable on this compiler.
- GCC, Clang, and MSVC strict compilation of the 25 preserved module implementations: **PASS**.
- GCC Release installed CMake package consumer: **1/1 CTest PASS**.
- Historical GitHub Actions commit `b5dbaeb`: **9/9 jobs PASS** before archive relocation, covering host matrix, sanitizers, and installed-package consumption: [workflow run](https://github.com/Vanderhell/combinera/actions/runs/45676373404). The post-relocation run is recorded in `docs/AUDIT.md` after push.
- CTest compiles each public header independently and, when C++ is available, all public headers together as C++98.
- Direct-call tests are present in maintained and preserved module test sources for all 25 public API symbols by the generated source inventory. This is not a substitute for reviewing assertions or oracle independence.

## Hardware

Current-source ESP32-S3 API-level validation: **HW NOT VERIFIED**. Per-function performance and isolated memory measurements have not been performed for this revision.
