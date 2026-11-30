<p align="center"><img src="assets/banner.svg" alt="Combinera"></p>

# Combinera

Combinera is a modular C99 library for combinatorial counting and ranking, permutation operations, deterministic sequence generators, and polygonal-number calculations.

## Capabilities

The library provides 25 independently callable operations for embedded and systems code. Each operation has its own public header and source file. Consult the API reference and function headers for exact mathematical definitions, supported domains, and failure behavior.

- C99 implementation with caller-owned inputs, outputs, and state
- Separate source translation units for selective integration
- No required operating-system service or dynamic allocation

## Build and test

```sh
cmake -S . -B build -DCOMBINERA_BUILD_TESTS=ON -DCOMBINERA_BUILD_ARCHIVED_MODULE_TESTS=ON -DCOMBINERA_BUILD_MODULE_SOURCE_CHECKS=ON -DCOMBINERA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For direct integration, include the header for each selected operation and compile its corresponding source file. For CMake consumers, use `add_subdirectory()` and link `Combinera::Combinera`; after installation, use `find_package(Combinera CONFIG REQUIRED)` and the same namespaced target. Tests are disabled by default when consumed as a dependency.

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

## Validation status

The current source tree has direct-call inventory for all 25 APIs. After preserving the original module archive under `tests/oracle/legacy_modules/`, GCC and Clang Debug/Release each pass 73/73 CTest entries; MSVC Debug/Release pass 69/69 (four optional int128 oracle tests are unavailable). The optional archive-source target builds on all three toolchains. The prior 9/9 GitHub Actions pass predates this relocation. Full independent contract review remains in progress. Current ESP32-S3 API-level validation is **HW NOT VERIFIED**. Per-function cycles and isolated flash, static RAM, and stack measurements are **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for the evidence and remaining work.

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
