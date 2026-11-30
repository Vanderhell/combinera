# Architecture

- `include/combinera/` contains 25 self-contained public C headers.
- `src/` contains one descriptive C99 translation unit per public function.
- `tests/` contains maintained tests, a staged package consumer, and test-only compatibility headers.
- `tests/oracle/legacy_modules/` retains the original module source and test corpus for optional validation. It is excluded from production and installation. CMake can build preserved module sources separately and register transformed test snapshots against the product target.
- `docs/` contains API, functional, validation, and performance documentation.

## Build and linking

CMake exports the static target `Combinera::Combinera`, supports installation and `find_package(Combinera CONFIG)`, and provides unique `COMBINERA_*` options. Production sources are explicitly listed. Tests and preserved module checks are opt-in for consumers.

For direct integration, include `include/` and compile only the selected `src/<operation>.c` files. The public surface uses the `combinera_` namespace and C linkage guards. The library has no declared operating-system, heap, or external-library requirement.

The build configuration verifies public header self-containment and combined C++ inclusion. It does not by itself prove all mathematical contracts or cross-library symbol uniqueness.
