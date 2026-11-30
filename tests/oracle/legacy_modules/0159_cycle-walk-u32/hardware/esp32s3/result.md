# ESP32-S3 device result: `rm_cycle_walk_u32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,884 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,224 bytes (6% of 327,680-byte SRAM); the test-only seen bitmap uses 32 bytes; 305,456 bytes reported free.

## On-device validation

Serial result: `RMDEVICE|rm_cycle_walk_u32|PASS|exhaustive_maps=1275|exhaustive_calls=163200|random=100000|cap_failures=5679|invalid=5|random_checksum=1449576845|bench_limit=200|bench_batch=100000|mean_cycles_x100=8341|min_cycles_x100=8340|max_cycles_x100=8342|cpu_mhz=240`.

- Exhaustively evaluated all inputs for 1,275 combinations: five odd affine permutations over the 8-bit domain and every limit from 1 through 255 (163,200 cycle-walk inputs). For each combination, outputs were unique and covered the complete `[0,limit)` interval.
- 100,000 deterministic cases over widths 1–16 compared bounded results and capped failures with a direct callback-loop oracle; all 5,679 capped failures preserved the output sentinel.
- Five invalid API cases covered zero limit, out-of-range input, zero cap, null callback, and null output; all preserved output where applicable.

The induced mapping is a permutation only when the callback is a permutation over an enclosing finite domain and remains in that domain. The wrapper cannot verify those callback preconditions. Failure at the caller cap is only a bounded timeout; it does not prove the callback is invalid.

## Timing and practical cost

For an 8-bit affine callback `5*x+1 mod 256` restricted to limit 200, ten batches of 100,000 attempts measured **83.41 cycles per input** at 240 MHz (83.40–83.42 batch means). This dense target interval returns quickly; cost depends on callback, input, and cap. Worst-case callback count is the caller's `max_steps`, so choose a defensible cap and budget.

## Embedded assessment

Useful for restricting a chosen finite-domain permutation to a non-power-of-two range when the enclosing domain is close in size and variable timing is acceptable. Not useful for tiny sparse ranges, strict constant-time behavior, or tight worst-case loops; direct bounded permutations are preferable. For security-sensitive ordering, the callback must itself be a reviewed cryptographic permutation and cycle-walk timing may leak information.

## Harness

`esp32s3.ino` uses 8-bit affine permutations as callbacks. It compares the helper to a direct bounded walk, enumerates induced restricted permutations, and checks failure atomicity.
