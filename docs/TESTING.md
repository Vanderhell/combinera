# Testing

## Build and run

Enable the test suite and strict warnings with:

```sh
cmake -S . -B build \
  -DCOMBINERA_BUILD_TESTS=ON \
  -DCOMBINERA_BUILD_EXTENDED_TESTS=ON \
  -DCOMBINERA_BUILD_EXTENDED_SOURCE_CHECKS=ON \
  -DCOMBINERA_STRICT_WARNINGS=ON \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build -C Debug --output-on-failure
```

Repeat with a separate build directory and `-DCMAKE_BUILD_TYPE=Release`. Test targets explicitly keep checks enabled in Release. Wide-integer reference tests are enabled when the compiler supports the required extension; production code does not depend on it.

## Recorded host results

| Compiler | Debug | Release | Configuration |
|---|---:|---:|---|
| GCC 16.1.0 | 75/75 PASS | 75/75 PASS | Strict C99, Windows x64 |
| Clang 22.1.8 | 75/75 PASS | 75/75 PASS | Strict C99, Windows GNU target |
| MSVC 19.42.34444 | 71/71 PASS | 71/71 PASS | Four optional extension-based tests unavailable |

The test configuration checks each public header as a standalone C translation unit and includes all public headers from one C++ translation unit when C++ is available. The optional extended source-check target compiles the corresponding implementation units with strict warnings.

The `cantor_unpair_u32` differential test uses an independent integer-square-root reference, checks the complete 16-bit low range, 100,000 fixed-seed 32-bit values, the maximum code, pair/unpair round trips, and invalid pointer behavior. The `permute_feistel32` test checks independent known-answer vectors, 65,536 low-domain inputs with key zero, 100,000 fixed-seed value/key pairs against a separately written reference, and inverse-round behavior. These tests are not exhaustive over the full 32-bit domains.

## Sanitizers and hardware

- Targeted Clang UBSan trap instrumentation for the `cantor_unpair_u32` differential test and pair/unpair implementation units: **PASS**.
- Whole-library UBSan: **NOT RUN**.
- AddressSanitizer: **NOT RUN**.
- ESP32-S3 API-level validation: **HW NOT VERIFIED**.

## Scope

Passing tests establish behavior for the tested vectors and configurations. They do not prove all documented contracts or every possible input. No test result in this document implies hardware timing or memory measurements.
