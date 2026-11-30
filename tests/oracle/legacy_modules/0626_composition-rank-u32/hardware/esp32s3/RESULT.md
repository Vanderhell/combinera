# ESP32-S3 validation: rm_composition_rank_u32

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. Device checks reported zero failures.

## Contract exercised

Ranks a positive ordered composition of `total` by its separator positions in colex order. The full rank space `C(total-1,part_count-1)` must fit uint32. `(total,part_count)=(0,0)` is the empty composition with rank zero. Zero-valued parts, wrong sums, invalid counts/pointers, and oversized rank spaces return false without changing the output.

## Device and host checks

- Device exhaustively enumerated all 65,535 positive compositions for totals 1..16 and compared their ranks against an independent Pascal-table separator oracle.
- Device checked 20,000 seeded larger compositions: 10,000 arbitrary full-width totals split into two positive parts, plus 10,000 three-part inputs with totals up to 65,536. These include high total values and the central uint32 rank-space boundary.
- Checked empty composition, known four-total ranks, largest fitting central class `(35,18)`, oversized `(36,18)`, zero/descending parts, incorrect sums, null pointers, and atomic failure behavior: PASS.
- Serial Python arbitrary-precision separator/`math.comb` oracle: 2,011 cases including full-width totals and invalid contracts: PASS; elapsed 2.507 s.
- Strict host GCC C11 smoke test and candidate Python differential suite passed. The research suite exhaustively checked all compositions for totals 1..16 and 20,000 seeded valid uint32 compositions.
- Research validation reports Clang-cl strict source compile PASS; MSVC and ASan/UBSan unavailable, as recorded in the experiment report.

## Timing and footprint

Device checks took 1,570,384 microseconds (about 1.57 s). A 10,000-call cycle-counter sample for three-part compositions with total 5,000 measured 1,316.35 cycles per generic API call. A direct formula for this fixed three-part case measured 28.17 cycles, about 46.7 times faster. The general API performs rank-space and input validation; fixed part counts can use substantially cheaper specialized expressions.

The Xtensa candidate object contained 340 bytes of text, zero data, and zero BSS. The full test firmware used 311,844 bytes of flash and 39,080 bytes of global RAM, including the test-only Pascal table; 288,600 bytes remained from the reported 327,680-byte dynamic-memory budget. Firmware totals include the test oracle and serial interface.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. Flash verification succeeded. No device sanitizer or alternate target compiler was used.

## Embedded use

Useful for dense indexing of positive ordered allocations when the complete rank space must fit uint32 and the part count varies. The cost is high relative to direct expressions for fixed small part counts; a local formula is preferable in those cases. Weak compositions that permit zeros are a distinct contract. The function is specialized for at most 32 parts and exact separator colex ordering.

## Artifacts

`esp32s3.ino` contains the exhaustive small-domain enumeration, table oracle, seeded full-width splits, invalid cases, and timing sample. `verify_device.py` compares serial output with Python arbitrary-precision combinatorics. `tests/host_smoke.c` retains known rank and boundary checks. The candidate source and C/C++-compatible header are isolated here.
