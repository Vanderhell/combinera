# ESP32-S3 device result: `rm_permute_feistel32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,468 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.
- The primitive itself has no tables, heap allocation, or hidden state.

## On-device validation

Serial result: `RMDEVICE|rm_permute_feistel32|PASS|known=5|exhaustive_low16=65536|random_inverse=200000|checksum=110920277|batch=100000|mean_cycles_x100=10650|min_cycles_x100=10649|max_cycles_x100=10650|cpu_mhz=240`.

- Five fixed value/key/output vectors, including zero, all ones, and mixed keys.
- Exhaustive round-trip over all 65,536 values with high 16 bits zero and key zero.
- 200,000 deterministic full-width value/key cases matched the independent round-function recurrence and reverse Feistel oracle.

Feistel bijectivity holds for every 32-bit key by the construction: each round maps `(L,R)` to `(R,L XOR F(R,key,r))`, whose inverse is `(L',R') -> (R' XOR F(L',key,r),L')`; the round function itself need not be invertible. Full enumeration of the 32-bit domain was not attempted.

## Timing and practical cost

Ten batches of 100,000 calls at key `0x12345678` measured **106.50 cycles per value** at 240 MHz (106.49–106.50 batch means), about 444 ns in this tight loop. The custom four-round 16-bit arithmetic is slower than the affine mapping alternative but does not need a lookup table.

## Embedded assessment

Useful for deterministic keyed ordering of 32-bit counters or addresses when reversible table-free mapping matters and secrecy is not required. It is not a cipher, has no cryptanalysis, and must not protect secrets or access control. A simple affine permutation costs less when visible algebraic structure is acceptable; use a reviewed cryptographic permutation for adversarial settings.

## Harness

`esp32s3.ino` links the isolated implementation in `permute_feistel32.c`. It contains a separately written forward reference and reverse-round inverse.
