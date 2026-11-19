# ESP32-S3 validation: rm_permutation_apply_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Applies a permutation with gather semantics: `result[i] = values[permutation[i]]`. `values` may contain arbitrary `uint32_t` data; the permutation must be a bijection over `[0,length)`. Category: exact integer combinatorics / vector indexing. Length is 1..32. The stateless function validates the permutation, uses a temporary output for exact or partial alias safety, and leaves output unchanged on invalid inputs.

## Device validation

- Exhaustively checked all 46,233 permutations for lengths 1..8 against the gather definition using distinct vector values: PASS.
- Tested 10,000 seeded random permutations through length 32 with arbitrary full-width vector values. Verified elementwise gather and uint64 sum conservation: PASS.
- Checked exact output aliasing with values and with permutation, partial overlap, duplicate and out-of-range entries, lengths 0 and 33, null pointers, and failure-output preservation: PASS.
- Device suite elapsed: 174,807 microseconds.
- Independent host GCC C11 smoke test and candidate Python test suite passed. Candidate research records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

For a length-32 vector and permutation, the 2,000-call ESP32-S3 sample measured 616 cycles per validated API call (about 2.57 microseconds at 240 MHz). A direct trusted gather loop measured 299 cycles (about 1.25 microseconds), so validation and alias-safe staging cost about 2.06 times the simple loop. The direct loop assumes a valid permutation and non-overlapping output.

Xtensa object size was 111 bytes of text, zero data, and zero BSS. The research compiler reports a 160-byte stack frame including the temporary 32-element output. Full test firmware used 311,244 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; those figures include the harness and oracle. The candidate allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header includes C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was used.

## Embedded usefulness

Useful when firmware must apply a short untrusted channel, state, or routing permutation to arbitrary values and needs rejection of malformed mappings plus safe overlap behavior. The operation has a small fixed upper bound and preserves output on failure.

Not useful for lengths above 32, trusted inputs where a direct gather loop is sufficient, or tight stack budgets where the 160-byte temporary frame is too expensive. The validation and staging cost roughly doubles runtime for a length-32 gather. If data and permutation are guaranteed disjoint and valid, a local scatter/gather loop is simpler.

## Artifacts

`esp32s3.ino` contains exhaustive and seeded cases, conservation checks, alias/overlap and invalid-input cases, and target timing. `verify_device.py` confirms test counts and zero failures. `tests/host_smoke.c` checks a known gather result; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original disposition.
