# Architecture

- `include/combinera/` contains the self-contained public C headers.
- `src/` contains the C99 implementation units, organized one operation per file for selective integration.
- `tests/` contains automated checks and package-consumer validation.
- `docs/` contains API, functional, test, audit, and performance documentation.

## Build and linking

CMake defines an explicit production source list and exports the static target `Combinera::Combinera`. Installation provides public headers, package configuration, and a version file for `find_package(Combinera CONFIG)`. Test and extended validation options are disabled by default for consumers.

For direct source integration, add the public include directory and compile the source file for each selected operation. Public names use the `combinera_` namespace. The implementation uses C99 and the public headers provide C++ linkage guards.

The library does not require an operating system, dynamic allocation, or external libraries. A combined header-inclusion build checks language compatibility; it is not by itself proof of cross-library symbol uniqueness or complete mathematical correctness.
