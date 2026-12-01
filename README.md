<p align="center"><img src="assets/banner.svg" alt="Combinera"></p>

# Combinera

Combinera is a portable C99 library for combinatorial counting and ranking, permutation operations, deterministic sequence generators, and polygonal-number calculations. Its small, independent operations suit embedded firmware, protocol utilities, compact indexers, and deterministic test-data generation.

## Capabilities

The library provides 25 callable operations, each available through a public header and a corresponding source file. The API covers pair/unpair mappings, compositions and partitions, permutations and bounded cycle walking, LFSR/LCG transitions, derangement counts, and polygonal numbers.

- C99 implementation with caller-owned inputs, outputs, and state
- Selective source integration and static-library linking
- No required operating-system services, heap allocation, or external libraries
- Public headers support C and C++ inclusion

See the [API reference](docs/API_REFERENCE.md) for signatures and documented behavior.

## Quick start

```c
#include <stdbool.h>
#include <stdint.h>
#include <combinera/cantor_pair_u32.h>

int main(void)
{
    uint32_t paired = 0u;
    return combinera_cantor_pair_u32(1u, 2u, &paired) && paired == 8u ? 0 : 1;
}
```

## Build and test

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

Use a separate build directory with `-DCMAKE_BUILD_TYPE=Release` to validate optimized builds. The test targets keep checks enabled in Release.

For CMake integration, use `add_subdirectory()` and link `Combinera::Combinera`. After installation, use `find_package(Combinera CONFIG REQUIRED)` and the same target. Tests are opt-in and are not built for dependency consumers by default.

For direct integration, include the selected header from `include/` and compile its corresponding source file from `src/` as C99.

## Validation status

GCC 16.1, Clang 22.1.8 (Windows GNU target), and MSVC 19.42 have each built and run the test suite in Debug and Release. The latest recorded runs passed 75/75 tests per configuration on GCC and Clang, and 71/71 on MSVC; MSVC omits four optional tests that require the `__int128` compiler extension. Strict-warning source checks are available for the test suite. These results are host validation, not exhaustive proof over all input values.

ESP32-S3 API-level validation is **HW NOT VERIFIED**. Per-operation cycle counts and isolated flash, static RAM, and stack measurements are **NOT MEASURED**. Details and limits are in [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md).

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)
- [Audit](docs/AUDIT.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
