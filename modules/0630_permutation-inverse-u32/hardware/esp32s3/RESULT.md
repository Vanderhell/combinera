# ESP32-S3 validation: rm_permutation_inverse_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Validates and inverts a permutation of `[0,length)`: output `q` satisfies both `q[p[i]]=i` and `p[q[i]]=i`. Category: exact integer combinatorics / permutation transforms. It is stateless, supports lengths 1..32, rejects null, malformed, or out-of-range inputs without changing output, and handles exact or partial input/output overlap by building a temporary result before publishing.

## Device validation

- Exhaustively checked all 46,233 permutations for lengths 1 through 8 against a separate search-based reference that finds each source index for every target value: PASS.
- Checked 10,000 deterministic random valid permutations with lengths 1 through 32; verified both inverse identities: PASS.
- Checked 5,000 exact in-place inversions, both partial-overlap directions, duplicate and out-of-range inputs, lengths 0 and 33, null pointers, and failure-output preservation: PASS.
- Device suite elapsed: 395,235 microseconds.
- Separate strict host GCC C11 smoke test and candidate Python suite passed. The candidate research report includes GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

For a reverse permutation of length 32, a 2,000-call ESP32-S3 sample measured 540 cycles per validated inversion (about 2.25 microseconds at 240 MHz). A direct `q[p[i]]=i` scatter for trusted, non-overlapping input measured 307 cycles (about 1.28 microseconds), so validation and alias-safe staging cost about 1.76 times this minimal operation. The scatter does not validate input and cannot safely support overlapping input/output.

Xtensa object size was 99 bytes of text, zero data, and zero BSS. The candidate research compiler reports a 160-byte stack frame including its 32-element temporary result. Full test firmware used 310,840 bytes of flash and 22,184 bytes of global RAM, with 305,496 bytes remaining from the reported 327,680-byte dynamic-memory budget; these totals include the test harness and oracle. The primitive itself allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. Flash write hashes passed. The experimental header includes C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl test harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the original research environment; no MCU sanitizer was used.

## Embedded usefulness

Useful when firmware receives an untrusted short permutation, needs its inverse, and requires atomic failure behavior or in-place/overlapping operation. Examples include bounded channel remapping, protocol index maps, and compact routing tables.

Not useful for lengths over 32, when input is trusted and a direct scatter is sufficient, or when 160 bytes of stack is too costly. The validation and temporary result are justified only when malformed-input rejection and alias safety matter. A caller-owned scratch buffer or domain-specific mapping can be preferable in stack-constrained code.

## Artifacts

`esp32s3.ino` contains exhaustive and seeded tests, search-based independent reference, alias/overlap cases, invalid-input checks, and the target timing comparison. `verify_device.py` confirms test counts and the zero-failure device result. `tests/host_smoke.c` retains mapping and alias smoke cases; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original research disposition.
