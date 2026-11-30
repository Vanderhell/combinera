# ESP32-S3 validation: rm_permutation_compose_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Validates two permutations of `[0,length)` and computes `result[i] = first[second[i]]` (first after second). Category: exact integer combinatorics / permutation transforms. Length is 1..32. The function is stateless, heap-free, alias-safe for input/output overlap, and preserves output on invalid pointers, lengths, duplicates, or out-of-range values.

## Device validation

- Exhaustively tested all 15,017 ordered pairs of permutations for lengths 1 through 5 against direct mathematical indexing: PASS.
- Tested 5,000 deterministic triples of random permutations through length 32, checking the composition formula and associativity `(a∘b)∘c = a∘(b∘c)`: PASS.
- Checked both identity laws, exact output aliasing with either input, partial overlap, duplicate and out-of-range elements in either input, lengths 0 and 33, null pointers, and failure-output preservation: PASS.
- Device suite elapsed: 176,197 microseconds.
- Separate strict host GCC C11 smoke test and candidate Python tests passed. Candidate research validation also records strict GCC and Clang-cl source checks; MSVC and sanitizers were unavailable.

## Timing and footprint

For two length-32 permutations, a 2,000-call ESP32-S3 cycle-counter sample measured 1,418 cycles per validated call (about 5.9 microseconds at 240 MHz). A direct trusted `result[i]=first[second[i]]` loop measured 299 cycles (about 1.25 microseconds), roughly 4.7 times faster. That loop omits input validation and temporary staging, so it does not provide malformed-input rejection or overlapping-buffer safety.

Xtensa object size was 183 bytes of text, zero data, and zero BSS. The candidate research compiler reports a 208-byte stack frame, including temporary output and call-frame needs. The full test firmware used 311,636 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; these include the harness and reference code. The candidate itself performs no heap allocation.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. Flash hashes verified. The experimental header uses C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the recorded environment; no MCU sanitizer was run.

## Embedded usefulness

Useful when untrusted short channel maps, state-index maps, or routing permutations need composition with validation, atomic failure behavior, and safe input/output overlap. The maximum length and stack cost are bounded and explicit.

Not useful when arrays are trusted and non-overlapping: the direct scatter loop is about 4.7 times faster and uses less temporary storage. Avoid it for lengths above 32 or stack-constrained paths where the 208-byte frame is too large. For one-off local compositions, a simple loop may suffice if the caller enforces the preconditions.

## Artifacts

`esp32s3.ino` contains exhaustive ordered-pair tests, seeded associativity checks, invalid and alias/overlap cases, and timing comparison. `verify_device.py` confirms case counts and zero failures. `tests/host_smoke.c` covers the specified composition order. `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for original contract and disposition.
