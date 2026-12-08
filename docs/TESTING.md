# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCOMBINERA_BUILD_TESTS=ON -DCOMBINERA_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 25/25 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.
- Host matrix: GCC 16.1.0 and Clang 22.1.8 (Windows GNU target), Debug and Release; MSVC 19.42.34444.0, Debug and Release ? configure, build and CTest passed.

## ESP32-S3 validation (2026-12-08)

- Result: `COMBINERA_HW_ALL_PASS`, 25/25 enabled direct test programs passed on ESP32-S3 rev v0.2 at 240 MHz.
- Build: ESP-IDF 5.5.1, Xtensa GCC 14.2.0, `-O3`; checks remain active with `-UNDEBUG`.
- The hardware runner excludes the package-consumer example. The embedded cycle-walk test mode was selected; two 65,536-byte visitation arrays were moved to static storage after reproducing task-stack exhaustion. Two test-only wide-integer oracles were replaced with overflow-checked C99 references. Production algorithms were unchanged.
- Full validation firmware image: 201,728 bytes. Per-API cycles and isolated library flash/RAM/stack usage were not measured.
