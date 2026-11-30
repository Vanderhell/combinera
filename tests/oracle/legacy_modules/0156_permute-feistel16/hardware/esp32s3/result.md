# ESP32-S3 device result: `rm_permute_feistel16`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,560 bytes (23% of the 1,310,720-byte app partition).
- Global data: 30,384 bytes (9% of 327,680-byte SRAM), including the test-only 8,192-byte bitset; the harness reported 297,296 bytes free.
- The primitive itself has no tables or persistent memory; the bitset is solely for exhaustive collision detection.

## On-device validation

Serial result: `RMDEVICE|rm_permute_feistel16|PASS|known=5|exhaustive=327680|keys=5|random_inverse=100000|checksum=943313045|batch=100000|mean_cycles_x100=11656|min_cycles_x100=11655|max_cycles_x100=11656|cpu_mhz=240`.

- Five known input/key/output vectors.
- For five keys (`0`, `1`, `UINT32_MAX`, `0x12345678`, `0xA5C39E71`), all 65,536 inputs were enumerated, checked for duplicate outputs, and the full output domain was confirmed present (327,680 mapped values total).
- 100,000 deterministic full-domain value/key pairs matched a separate round-function oracle and inverted through reverse Feistel rounds to the original input.

## Timing and practical cost

Ten batches of 100,000 calls at fixed key `0x12345678` measured **116.56 cycles per permutation** at 240 MHz (116.55–116.56 batch means), about 486 ns in this tight loop. Four rounds and byte multiplication make it materially slower than affine mappings. It avoids a 128 KiB lookup table; the test's 8 KiB bitmap is not part of the production primitive.

## Embedded assessment

Useful for deterministic reordering of 16-bit IDs or samples when a table-free keyed permutation is wanted and secrecy is not required. It is explicitly not a cipher: the 16-bit domain is exhaustively searchable, the key schedule is small, and the custom round function has no security analysis. Use a reviewed cryptographic permutation/cipher for confidentiality or adversarially secure ordering. A simple affine permutation is faster when visibly structured ordering is acceptable.

## Harness

`esp32s3.ino` links the isolated C implementation in `permute_feistel16.c`. Its independent oracle uses reverse-round inversion; the exhaustive bitmap belongs only to the test sketch.
