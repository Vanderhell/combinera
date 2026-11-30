# ESP32-S3 validation: rm_derangement_count_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Returns the exact number of derangements (permutations with no fixed points), `D(n)`, for `n=0..13`. Category: exact integer combinatorics / permutation counting. The routine is stateless, O(n) with at most 12 recurrence steps, uses no heap or global state, and leaves output unchanged for null output or `n>13`.

## Device validation

- Compared all 14 supported inputs with independent inclusion-exclusion `D(n)=Σ(-1)^k C(n,k)(n-k)!`, computed using 64-bit intermediates on the device and Python arbitrary-precision integers on the host: PASS.
- Verified `D(0)=1`, `D(1)=0`, and maximum fitting result `D(13)=2,290,792,932`; rejected `n=14` and `UINT32_MAX` with output preservation: PASS.
- Checked 10,000 seeded full-width invalid inputs and 1,000 repeated calls at `n=13`: PASS.
- Device computation suite elapsed: 2,891 microseconds. Python independently compared every value from the device dump.
- Separate strict host GCC C11 smoke test and candidate Python test suite passed. Candidate research records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

A 10,000-call ESP32-S3 sample at `n=13` measured 158 cycles per recurrence call (about 0.66 microseconds at 240 MHz). A precomputed 14-entry lookup measured 13 cycles per access (about 54 nanoseconds), roughly 12 times faster, at 56 bytes of table storage. The recurrence uses less ROM and remains bounded, but a lookup table is preferable for repeated queries when 56 bytes are available.

Xtensa object size was 49 bytes of text, zero data, and zero BSS. Candidate research evidence reports an 8-byte stack frame. Full test firmware used 310,760 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; these totals include test and serial support. The candidate itself allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header includes C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for occasional exact derangement counts in a small configuration or diagnostic calculation where a 56-byte table is undesirable and sub-microsecond computation is acceptable. It can also support bounded probability or combinatorial calculations that need a validated exact count.

Not useful for `n>13`, frequent queries, or tight real-time code where a small lookup table is faster. It counts permutations only; it does not generate a random derangement or validate a shuffle. The input cutoff is part of the contract because the next result exceeds `uint32_t`.

## Artifacts

`esp32s3.ino` contains the independent inclusion-exclusion oracle, all-domain and invalid-input checks, repeated maximum calls, and timing. `verify_device.py` compares all device outputs with Python integers. `tests/host_smoke.c` retains endpoint checks; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original research result.
