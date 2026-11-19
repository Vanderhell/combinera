# ESP32-S3 validation: rm_pentagonal_number_u32

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. Board self-checks reported zero failures.

## Contract exercised

Computes exact `P(n)=n*(3*n-1)/2` for uint32 input, returning the value as uint64. The result fits through `n=3,506,826,112`; `n=3,506,826,113` and larger inputs overflow uint64, return false, and preserve the output. Null output returns false.

## Device and host checks

- Board exhaustively checked `n=0..1,000,000` against a direct uint64 formula whose intermediate is in range for this prefix: PASS.
- Checked 9 edge inputs including 0..4, the two exact overflow-transition neighbors, and `UINT32_MAX`, with expected output constants and atomic failure behavior: PASS.
- Checked 100,000 seeded full-width uint32 values for the overflow threshold. For each representable nonzero value, also verified the independent recurrence `P(n)-P(n-1)=3*n-2`: PASS.
- Null output rejection: PASS.
- Serial Python arbitrary-precision oracle: 1,010 values, including boundary values and 1,000 seeded full-width inputs, exact results and overflow atomicity: PASS; elapsed 1.075 s.
- Strict host GCC C11 test passed the exhaustive prefix, exact transition binary search, endpoints, and 1,000,000 seeded uint32 values against `__uint128_t` oracle.
- Research validation reports Clang-cl strict source compile PASS; MSVC and ASan/UBSan unavailable, as recorded in the experiment report.

## Timing and footprint

Board self-checks took 377,263 microseconds (about 0.377 s). A 1,000-call cycle-counter benchmark with varying `n` from 1 through 128 measured 78.53 cycles per API call. An iterative recurrence for the same varying index range measured 1,485.14 cycles per call in this build, about 18.9 times the API cost. This is a target/build-specific timing sample.

The Xtensa candidate object contained 96 bytes of text, zero data, and zero BSS. The complete test firmware used 329,276 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained from the reported 327,680-byte dynamic-memory budget. Firmware totals include test and serial code and are not primitive-only costs.

## Build and target

Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. Flash verification succeeded. No device sanitizer or alternate target compiler was run.

## Embedded use

Useful when firmware indexes pentagonal structures or sequence layouts and needs an exact uint64 value with an explicit overflow result. Its constant-time calculation is much faster than iterating to moderate indices on this target. The operation remains niche; for another figurate family, use its own mapping, and for very constrained targets a local checked formula may be sufficient. Floating point is unnecessary for exact integer values.

## Artifacts

`esp32s3.ino` runs prefix, transition, random full-width, recurrence, and timing checks. `verify_device.py` compares serial replies with Python big integers. `tests/host_differential.c` retains the research `__uint128_t` differential harness. The copied C implementation and `roundmath/` header are the target build inputs.
