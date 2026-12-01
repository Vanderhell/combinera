# Audit summary

## Public surface

- 25 callable public functions are declared in `include/combinera/`.
- The production library builds from 25 C translation units in `src/`.
- CMake exposes the static target `Combinera::Combinera` and installs the public headers and package configuration.
- No production algorithm changes are included in the current productization revision.

## Validation evidence

The latest recorded strict C99 Debug and Release test runs report:

| Toolchain | Debug | Release | Notes |
|---|---:|---:|---|
| GCC 16.1.0 | 75/75 PASS | 75/75 PASS | Windows x64; extended tests and source checks enabled |
| Clang 22.1.8 | 75/75 PASS | 75/75 PASS | Windows GNU target; extended tests and source checks enabled |
| MSVC 19.42.34444 | 71/71 PASS | 71/71 PASS | Four optional `__int128` reference tests are unavailable |

Tests compile public headers independently and together as C++ when a C++ compiler is available. Tests keep checks active in Release. The results are finite test evidence and do not establish exhaustive correctness across every possible input.

## Defects and limits

No production algorithm defect was reproduced in the latest productization review. This statement does not claim a formal proof of every API contract.

- AddressSanitizer: **NOT RUN**.
- Whole-library UndefinedBehaviorSanitizer: **NOT RUN**. Targeted Clang UBSan trap instrumentation for the pair/unpair differential test and its implementation passed.
- ESP32-S3 API-level validation: **HW NOT VERIFIED**.
- Per-operation performance and isolated flash, static RAM, and stack measurements: **NOT MEASURED**.

Refer to [Testing](TESTING.md) and [Performance](PERFORMANCE.md) for scope and methodology.
