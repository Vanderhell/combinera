# ESP32-S3 validation: rm_combination_prev_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Mutates a sorted k-subset of `[0,universe)` to its immediate predecessor in lexicographic combination order. It rejects invalid or already-first combinations without changing the array. Category: exact integer combinatorics / bounded subset iteration. The function is stateless, uses no heap, supports `1<=k<=universe<=32`, and performs O(k) work.

## Device validation

- Walked every lexicographic chain for every `k` and universe `1..16`, verifying with an independent combinatorial lex-rank oracle that each successful call decreases rank by exactly one. This covered 130,918 predecessor transitions and every first-combination termination: PASS.
- Tested 10,000 deterministic random valid combinations through universe 32; rank decreased by one, outputs remained strictly increasing, and first-combination failures preserved input: PASS.
- Checked singleton at universe 32, full-cardinality first combination, unsorted/duplicate and out-of-range arrays, k=0, k>universe, universe 33, null input, and unchanged failure cases: PASS.
- Device suite elapsed: 1,523,195 microseconds.
- Separate strict host GCC C11 smoke test and candidate Python suite passed. Candidate research also records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

For repeated predecessor steps at universe 32 and k=16, a 2,000-call ESP32-S3 sample measured 307 cycles per validated call (about 1.28 microseconds at 240 MHz). A trusted update loop without validation measured 149 cycles (about 0.62 microseconds), around 2.05 times faster. The trusted loop assumes valid sorted input and does not provide the candidate's invalid-input preservation.

Xtensa object size was 153 bytes of text, zero data, and zero BSS. Candidate research reports a 16-byte stack frame. The full test firmware used 311,168 bytes of flash and 22,192 bytes of global RAM, leaving 305,488 bytes from the reported 327,680-byte dynamic-memory budget; totals include the large rank oracle and test harness. The primitive itself allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header uses C++ linkage guards for Arduino. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for bounded reverse iteration over small lexicographically ordered subsets, such as stepping backward through compact search states or combinatorial test vectors. It mutates caller-owned storage and needs no allocation.

Not useful when only forward iteration is needed, when universe or subset size exceeds 32, or when a more general combination iterator already owns the state. The complete subset has no predecessor, so callers must handle false as normal end-of-range behavior. On trusted inputs, a local update loop avoids validation cost.

## Artifacts

`esp32s3.ino` contains the complete rank-decrement chains, seeded rank checks, boundary/invalid cases, and timing sample. `verify_device.py` verifies counts and zero failures. `tests/host_smoke.c` retains one known transition; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original research disposition.
