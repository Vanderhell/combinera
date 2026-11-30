# ESP32-S3 device result: `rm_lcg_step_u32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,584 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.

## On-device validation

Serial result: `RMDEVICE|rm_lcg_step_u32|PASS|boundaries=5|exhaustive=16777216|full_period_cycles=2097152|random=100000|composition=10000|longrun=1000000|final_state=15D54C41|run_checksum=41D71D40|random_checksum=3665580480|bench_batch=100000|mean_cycles_x100=3015|min_cycles_x100=3014|max_cycles_x100=3016|cpu_mhz=240`.

- Five boundary cases, including all-zero inputs, all-ones wrap, conventional LCG constants, and a high-bit multiplication case.
- Exhaustive 8-bit domain: all `256^3 = 16,777,216` state/multiplier/increment combinations compared with modulo-256 arithmetic.
- Full-period property on the reduced 8-bit domain: all 8,192 choices where multiplier is 1 modulo 4 and increment is odd traversed all 256 states and returned to the seed (2,097,152 transitions total).
- 100,000 deterministic full-width random triplets checked against a widened uint64 oracle followed by modulo `2^32` reduction.
- 10,000 composition identities checked against independently widened affine coefficients.
- One million conventional `a=1664525`, `c=1013904223` transitions from seed 1 matched each reference step; final state `0x15D54C41`, XOR checksum `0x41D71D40`.

For modulus `2^32`, Hull-Dobell reduces to odd increment and multiplier congruent to 1 modulo 4 for a full period. The device exhaustively demonstrated this rule at width 8; it did not enumerate the full 32-bit period. The general result follows from the parameter conditions, not from the million-step sample.

## Timing and practical cost

Ten batches of 100,000 calls using the conventional fixed parameters measured **30.15 cycles per call** at 240 MHz (30.14–30.16 batch means), roughly 126 ns in this tight loop. The primitive itself is one uint32 multiplication and addition, with all arithmetic wrapping by C unsigned semantics. Actual cost depends on target multiply hardware, compiler, and API call context.

## Embedded assessment

Use when firmware needs a configurable affine transition for a legacy sequence, reproducible diagnostics, or a controlled test stream and owns parameter selection. This function does not validate parameters, improve LCG quality, or provide output scrambling. Full period alone does not prevent weak low-bit patterns. A direct multiply/add is simpler for a one-off use; xorshift32 or splitmix32 is clearer for fixed generators; a reviewed modern PRNG is preferable when output quality matters.

## Harness

`esp32s3.ino` calls the isolated C implementation in `lcg_step_u32.c`; the widened oracle uses uint64 multiply/add before truncation. The harness is test code and not part of the primitive.
