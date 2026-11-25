# Testing Combinera

## Strict C99 test build

```sh
cmake -S . -B build -DCOMBINERA_BUILD_TESTS=ON -DCOMBINERA_BUILD_ARCHIVED_MODULE_TESTS=ON -DCOMBINERA_BUILD_MODULE_SOURCE_CHECKS=ON -DCOMBINERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build -C Debug --output-on-failure
```

Repeat in a separate build directory with `-DCMAKE_BUILD_TYPE=Release`. Test targets explicitly undefine `NDEBUG`, so checks remain active in Release. Optional `__int128` oracle tests are enabled when the compiler supports them; the extension is isolated to tests and not used by production sources.

## Results

- GCC 16.1.0, Windows x64, Ninja, Debug, strict warnings: **73/73 CTest PASS** (2026-11-25).
- GCC 16.1.0, Windows x64, Ninja, Release, strict warnings: **73/73 CTest PASS** (2026-11-25).
- GCC strict compilation of the 25 preserved module implementations: **PASS**.
- GCC Release installed CMake package consumer: **1/1 CTest PASS**.
- GitHub Actions commit `b5dbaeb`: **9/9 jobs PASS**, covering GCC and Clang Debug/Release, MSVC Debug/Release, GCC ASan, GCC UBSan, and installed-package consumption: [workflow run](https://github.com/Vanderhell/combinera/actions/runs/45676373404).
- CTest compiles each public header independently and, when C++ is available, all public headers together as C++98.
- Direct-call tests are present in maintained and preserved module test sources for all 25 public API symbols by the generated source inventory. This is not a substitute for reviewing assertions or oracle independence.

## Hardware

Current-source ESP32-S3 API-level validation: **HW NOT VERIFIED**. Per-function performance and isolated memory measurements have not been performed for this revision.
