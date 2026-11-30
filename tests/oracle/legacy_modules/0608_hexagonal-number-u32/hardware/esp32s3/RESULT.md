# ESP32-S3 validation: rm_hexagonal_number_u32

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. Board self-checks reported zero failures.

## Contract exercised

Computes the exact hexagonal value `H(n)=n*(2*n-1)` for uint32 index `n`, returning uint64. The result fits through `n=3,037,000,500`; `n=3,037,000,501` and larger values return false without changing the output. Null output returns false.

## Device and host checks

- Device exhaustively checked `n=0..1,000,000` against a direct uint64 multiplication reference: PASS.
- Checked 9 explicit values including the exact fit/overflow transition and `UINT32_MAX`; invalid overflow preserved the output: PASS.
- Checked 100,000 seeded uint32 indices for expected overflow status. For each representable nonzero value, verified `H(n)-H(n-1)=4*n-3`: PASS.
- Null output rejection: PASS.
- Serial Python arbitrary-precision oracle: 1,009 values, including transition neighbors and 1,000 seeded full-width indices; exact output and overflow atomicity passed. Elapsed 1.004 s.
- Strict host GCC C11 test passed the 1,000,001-value prefix, exact transition search, endpoint cases, and 1,000,000 seeded values against an independent `__uint128_t` oracle.
- Research validation reports Clang-cl strict source compile PASS; MSVC and ASan/UBSan unavailable, as recorded in the experiment report.

## Timing and footprint

Device checks took 329,236 microseconds (about 0.329 s). A 1,000-call cycle-counter sample with varying indices from 1 through 128 measured 71.95 cycles per API call. An iterative hexagonal recurrence over the same varying indices measured 1,476.69 cycles per call in this build, about 20.5 times the API cost. This is target and build specific.

The Xtensa candidate object contained 67 bytes of text, zero data, and zero BSS. The complete test firmware used 329,232 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained from the reported 327,680-byte dynamic-memory budget. Firmware totals include test and serial code and are not primitive-only costs.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. Flash verification succeeded. No device sanitizer or alternate target compiler was used.

## Embedded use

Useful for firmware that indexes hexagonal figurate sequences and needs exact uint64 results with explicit overflow signaling. The constant-time calculation substantially reduced work compared with recurrence iteration in this board test. The use case is specialized; a local checked formula is also small, and triangular indexing may suit some data models. Floating point is unnecessary for exact integer output.

## Artifacts

`esp32s3.ino` runs the prefix, overflow threshold, random full-width, recurrence, and timing checks. `verify_device.py` compares serial replies with Python big integers. `tests/host_differential.c` retains the research `__uint128_t` differential harness. The copied C implementation and `roundmath/` header are the isolated target build inputs.
