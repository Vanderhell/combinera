# ESP32-S3 validation: rm_composition_count_u32

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. Device checks reported zero failures.

## Contract exercised

Counts ordered compositions of `total` into exactly `parts` strictly positive integers. For `(0,0)`, the empty composition count is one. Impossible cases (`parts==0` other than the empty case, or `parts>total`) return exact zero. Otherwise the count is `C(total-1,parts-1)`. If the exact count exceeds uint32, the function returns false and preserves the output. Null output returns false.

## Device and host checks

- Device checked 650 `(total,parts)` pairs across totals 0..24 and parts 0..25 against a memoized recursive positive-composition reference.
- Device checked 100,000 seeded full-width uint32 pairs against overflow/impossible/special-case and bounded binomial reference logic; failure atomicity was checked.
- Explicitly checked `(0,0)`, impossible cases, `(35,18)` fit, `(36,18)` first central overflow, `(UINT32_MAX,1)`, `(UINT32_MAX,2)`, and `(UINT32_MAX,UINT32_MAX)`.
- Serial Python arbitrary-precision `math.comb` oracle checked 2,512 boundary and seeded cases, including full-width pairs selected to keep exact evaluation bounded: PASS; elapsed 2.304 s.
- Strict host GCC C11 test passed its independent recursive small-domain reference and boundary cases; the candidate's Python oracle test passed.
- Research validation reports Clang-cl strict source compile PASS; MSVC and ASan/UBSan unavailable, as documented in the experiment report.

## Timing and footprint

Device checks took 102,592 microseconds (about 0.103 s). A 10,000-call cycle-counter sample for `total=1000..1031, parts=3` measured 227.82 cycles per generic API call. The corresponding direct fixed-case binomial formula measured 11.12 cycles, about 20.5 times faster. The general API provides bounded overflow-safe semantics across the input domain, but callers with a fixed small `parts` value can use a much cheaper specialized expression.

The Xtensa candidate object contained 89 bytes of text, zero data, and zero BSS. The full test firmware used 329,068 bytes of flash and 27,816 bytes of global RAM, including the test-only recursive memo table; 299,864 bytes remained from the reported 327,680-byte dynamic-memory budget. Firmware totals include test and serial code, not only the primitive.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. Flash verification succeeded. No device sanitizer or alternate target compiler was used.

## Embedded use

Useful for bounded schedule/configuration enumeration where firmware needs the number of ordered positive allocations and must distinguish a valid zero count from uint32 overflow. If zero-valued parts are allowed, this is the wrong contract; use the weak-composition formula. If `parts` is fixed and small, a specialized local binomial calculation is much faster on this MCU. The function is not needed in typical control or DSP loops.

## Artifacts

`esp32s3.ino` runs the recursive small-domain oracle, seeded full-width checks, boundaries, and timing. `verify_device.py` compares serial replies against Python arbitrary-precision combinatorics. `tests/host_differential.c` retains the experiment's host reference. The candidate source and C/C++-compatible header are isolated here.
