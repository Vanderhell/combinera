# Combinera audit register

## Inventory

- Original module archive: 25 packages and 99 files retained under
  `tests/oracle/legacy_modules/`. No production algorithm changed in the move.

- Public callable API: **25 functions**, one per installed operation header.
- Product implementations: **25 C translation units**.
- Every installed function header has a located direct-call source in the maintained tests or preserved module test corpus, according to the generated source inventory.
- The product header and implementation names use the `combinera_` namespace. Original operation bodies were mechanically moved and namespaced; no algorithm redesign was intended.

## Validation evidence

- Added a maintained direct differential test for `combinera_cantor_unpair_u32`. Its independent restoring integer-square-root reference derives the Cantor diagonal from `8*z+1`; it covers the full 16-bit low range, 100,000 deterministic uint32 values, UINT32_MAX, pair round-trips, NULL pointers and aliased output rejection. GCC 16.1.0 strict C99 Debug and Release: **75/75 CTest PASS** in each configuration, with archived oracles enabled. No production defect was found.
- Clang 22.1.8 Windows GNU-target UBSan trap instrumentation compiled and executed the maintained differential test and pair/unpair source files successfully. This is targeted UB instrumentation, not a complete library sanitizer run. ASan was not run because the GNU-target runtime is missing; the installed MinGW GCC also has no `libubsan`.

- GCC 16.1 strict Debug/Release on the current revision: **74/74 CTest PASS** per configuration, including `permute_feistel32_differential`.
- Clang 22.1.8 Windows GNU strict Debug/Release on the preceding test revision: **73/73 CTest PASS** per configuration; Clang int128 oracle tests enabled. The new Feistel test has not been run with Clang.
- MSVC 19.42.34444 Debug/Release on the preceding test revision: **69/69 CTest PASS** per configuration. Four int128-only oracle programs are unsupported by MSVC; the new Feistel test has not been run with MSVC.
- The 25 preserved module implementations compile in separate strict-warning targets with GCC, Clang, and MSVC. The installed Release package consumer passed **1/1** on the earlier revision; current revision NOT RUN.
- Historical remote CI passed all 9 jobs on pre-relocation commit [b5dbaeb](https://github.com/Vanderhell/combinera/actions/runs/45676373404). Post-relocation CI result is recorded after push below.
- Current-source ESP32-S3 API validation is **HW NOT VERIFIED**; cycle and isolated memory measurements are not established.

- The new Feistel test compares a fixed set of outputs independently generated
  with Python integer arithmetic, exhaustively checks the 16-bit low-input
  subset under key zero, and validates 100,000 deterministic full-width pairs
  against a reverse-round inverse. This does not constitute a complete
  32-bit-domain enumeration or a cryptographic security audit.

## Limitations and remaining audit work

- Direct-call inventory is not a semantic test-quality review. Validate independent references, full input domains, overflow/error behavior, and output preservation per function before declaring a production readiness audit complete.
- Original research package ownership and equivalence across the complete collection remain under central reconciliation; package counts are not unique primitive counts.
- Check selective source integration, installation/export, and combined linking before release readiness.

## Defects

No production algorithm defect has been reproduced during this namespacing/build pilot. No production algorithm was modified.
