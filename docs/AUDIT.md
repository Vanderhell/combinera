# Combinera audit register

## Inventory

- Public callable API: **25 functions**, one per installed operation header.
- Product implementations: **25 C translation units**.
- Every installed function header has a located direct-call source in the maintained tests or preserved module test corpus, according to the generated source inventory.
- The product header and implementation names use the `combinera_` namespace. Original operation bodies were mechanically moved and namespaced; no algorithm redesign was intended.

## Validation evidence

- GCC 16.1.0, strict warnings, C99, Debug and Release: **73/73 CTest PASS** per configuration (2026-11-25). This includes 25 standalone public-header checks, a combined C++98 header check, 23 maintained tests, and preserved module tests.
- The 25 preserved module implementations compile as a separate GCC strict-warning C99 target. The installed Release package consumer passes **1/1**.
- Remote CI passed all 9 jobs, covering GCC/Clang/MSVC Debug and Release, ASan, UBSan, and installed package consumption. The exact run is linked from `TESTING.md`.
- Current-source ESP32-S3 API validation is **HW NOT VERIFIED**; cycle and isolated memory measurements are not established.

## Limitations and remaining audit work

- Direct-call inventory is not a semantic test-quality review. Validate independent references, full input domains, overflow/error behavior, and output preservation per function before declaring a production readiness audit complete.
- Original research package ownership and equivalence across the complete collection remain under central reconciliation; package counts are not unique primitive counts.
- Check selective source integration, installation/export, and combined linking before release readiness.

## Defects

No production algorithm defect has been reproduced during this namespacing/build pilot. No production algorithm was modified.
