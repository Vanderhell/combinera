# ESP32-S3 validation: rm_cycle_decompose_small_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The on-device suite reported zero failures.

## What it does and category

Validates a permutation of `[0,length)` and labels its disjoint cycles. Cycle labels are assigned in increasing order of each cycle's minimum element; the output also contains the number of cycles. Category: exact combinatorics / permutation graph analysis. Length is 1..32. The routine is stateless, heap-free, and does not publish either output until validation and traversal complete.

## Device validation

- Exhaustively tested all 46,233 permutations for lengths 1..8 against an independent minimum-representative oracle. The oracle computes each element's minimum cycle representative and ranks representatives, rather than using the implementation's visitation-order labeling: PASS.
- Tested 10,000 deterministic random permutations through length 32; checked labels, cycle count, and that `cycle_of[i] == cycle_of[permutation[i]]`: PASS.
- Checked 32 fixed points, one 32-element cycle, duplicate and out-of-range values, invalid lengths, null pointers, and preservation of both outputs on failure: PASS.
- Device suite elapsed: 388,457 microseconds.
- Separate host GCC C11 smoke test and candidate Python suite passed. The candidate report records strict GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

For a seeded 32-element permutation, the 2,000-call ESP32-S3 sample measured 1,024 cycles per validated decomposition (about 4.27 microseconds at 240 MHz). A trusted traversal without validation or temporary publication measured 656 cycles (about 2.73 microseconds), about 1.56 times faster. The trusted variant assumes a valid permutation and does not preserve outputs atomically on invalid input.

Xtensa object size was 200 bytes of text, zero data, and zero BSS. Candidate research evidence reports a 64-byte stack frame. The full test firmware used 311,196 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; firmware totals include harness and oracle. The candidate uses no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header has C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful in firmware that needs to count and group cycles of a short validated routing, channel, or state permutation, for example to report independent loops in a mapping or derive permutation properties. The fixed upper bound makes work small and predictable.

Not useful for permutations longer than 32 or when the mapping is already trusted and a caller-local traversal is enough. Validation and delayed publication add about 56% to the measured trusted traversal time. If only parity or cycle count is needed, a narrower operation may avoid storing every label. The 64-byte stack and two output pointers must fit the target's constraints.

## Artifacts

`esp32s3.ino` contains exhaustive and seeded permutation checks, the minimum-representative oracle, fixed-point and long-cycle cases, invalid-input tests, and timing. `verify_device.py` checks on-device counts and failure status. `tests/host_smoke.c` retains a two-cycle example; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original disposition.
