# ESP32-S3 validation: rm_composition_unrank_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG) using Arduino CLI 1.4.1 and ESP32 Arduino core 3.3.10. The on-device suite reported zero failures.

## What it does and category

Maps a dense colex rank to one ordered composition of `total` into positive integer parts. Category: exact combinatorics / ranking and unranking. It is stateless, uses caller-owned output, no heap, and supports at most 32 parts. Empty `(total=0, part_count=0, rank=0)` maps to the empty composition. Other inputs must have a complete rank space no larger than `2^32`; invalid calls return false and preserve output.

## Device validation

- Exhaustively checked all 1,023 positive compositions with totals 1 through 10 against a separate Pascal-table separator decoder.
- Checked 10,000 deterministic full-width `uint32_t` totals with two parts, where the expected split is independently known directly from the rank.
- Checked 1,000 seeded valid random rank/unrank cases over totals 2 through 64 and part counts up to 32 against the device Pascal-table decoder.
- Checked endpoints including `(35,18,2333606219)`, 32 singleton parts, empty input, rank at/above the class limit, oversized rank space `(36,18)`, null pointer, short capacity, and output preservation: PASS.
- Device suite elapsed: 580,517 microseconds for 12,023 main checks, plus the cycle timing sample. No reset or watchdog event occurred.
- A separate Python arbitrary-precision `math.comb` colex-block oracle compared 360 serial requests (200 full-width two-part values, 148 seeded small valid ranks, and 12 valid/invalid boundary cases): PASS in 0.756 seconds. Its two-part oracle uses the exact closed form `[rank+1, total-rank-1]`, avoiding rank-proportional reference work.
- Strict host C11 smoke test and the candidate research suite passed before the device run; the research suite exhaustively enumerates totals through 16 and includes seeded differential cases. See `docs/result.md` for compiler and host validation details.

## Timing and footprint

The ESP32-S3 cycle-counter sample for 100 decodes of `(total=35, part_count=18)` measured 29,751 API cycles per call (about 124 microseconds at 240 MHz). A precomputed cumulative-block table decoder measured 1,365 cycles per call (about 5.7 microseconds), roughly 21.8 times faster, at the cost of table storage and setup; this is a timing comparison, not a like-for-like memory comparison. The general API's bounded binary searches and validation are therefore relatively costly for repeated fixed-domain decoding.

The full test firmware occupied 312,344 bytes of flash and reported 39,080 bytes of global RAM, with 288,600 bytes remaining from the reported 327,680-byte dynamic-memory budget. These totals include the serial harness and its 64-by-33 `uint64_t` Pascal oracle table, so they are not candidate-only footprint. Xtensa `size` on the ELF reported text 220,435, data 91,941, BSS 600,328; the ELF section totals include platform/runtime sections and are not a substitute for per-candidate object size. No isolated device object-size figure was obtained in this build.

## Build and target

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. The uploader verified hashes for bootloader, partition table, and application flash. No device sanitizer or alternate target compiler was used.

## Embedded usefulness

Useful when firmware needs exact dense indexing for compositions with a variable number of positive parts and rank spaces constrained to 32 bits, such as compact enumeration of bounded allocations or combinatorial test vectors. It belongs to integer combinatorics, not signal-path arithmetic. For fixed two-part decoding, use the direct split formula; for repeated broad decoding with known bounds, a precomputed table may be faster if ROM/RAM permits.

Not useful for weak compositions that allow zero parts, rank spaces larger than `2^32`, or real-time hot loops with fixed small cardinalities where direct formulas are simpler and much faster. Part count is capped at 32. The cumulative-block timing oracle stores a table and is unsuitable as a universal replacement.

## Artifacts

`esp32s3.ino` contains the device suite and timing harness; `verify_device.py` performs the independent Python serial comparison; `tests/host_smoke.c` retains host smoke cases; `roundmath/` contains the copied public header. The candidate implementation remains isolated from production and the research result remains the disposition authority.
