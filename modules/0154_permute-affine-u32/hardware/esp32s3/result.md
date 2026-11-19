# ESP32-S3 device result: `rm_permute_affine_u32`

## Device and build

- ESP32-S3 revision v0.2, 240 MHz, 8 MiB PSRAM present (not used); USB serial/JTAG on COM36.
- Arduino-ESP32 core 3.3.10 / Xtensa GCC 14.2.0.
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Sketch flash image: 310,728 bytes (23% of the 1,310,720-byte app partition).
- Global data: 22,192 bytes (6% of 327,680-byte SRAM); 305,488 bytes reported free.

## On-device validation

Serial result: `RMDEVICE|rm_permute_affine_u32|PASS|known=4|exhaustive=8388608|valid=100000|invalid=100000|null=1|checksum=1044334080|api_cycles_x100=3115|api_min_x100=3115|api_max_x100=3115|raw_cycles_x100=401|raw_min_x100=401|raw_max_x100=402|cpu_mhz=240`.

- Four fixed cases cover identity multiplier, odd endpoints, wraparound, and mixed values.
- Exhaustively tested every 8-bit value for every odd 8-bit multiplier and every 8-bit increment (8,388,608 maps); each map visited each 8-bit output once.
- 100,000 deterministic full-width odd-multiplier cases matched a widened arithmetic oracle and were inverted with a 32-bit modular inverse computed by Newton iteration.
- 100,000 even-multiplier cases were rejected without modifying the output sentinel.
- Null output pointer was rejected.

## Timing and practical cost

Ten batches of 100,000 transitions with fixed odd multiplier `0x9E3779B9` and increment `0x61C88647` measured **31.15 cycles per call** for the validating pointer API and **4.01 cycles per call** for the direct affine expression, at 240 MHz. Both advanced to the same state in each batch. This comparison includes the function call, oddness/null checks, and output store; it does not isolate arithmetic instruction cost. It shows that runtime validation and pointer API have a substantial cost when parameters are already known valid at compile time.

## Embedded assessment

Use where runtime inputs require a checked guarantee that an affine uint32 mapping is bijective and callers need failure to leave the output untouched. For fixed odd parameters, validate once and use a direct expression or a local unchecked helper to reduce cost. This affine map is not cryptographic and does not provide strong diffusion. The test image contains the harness; the primitive itself has no tables, heap use, or hidden state.

## Harness

`esp32s3.ino` calls the isolated implementation in `permute_affine_u32.c`. The widened arithmetic oracle and modular-inverse code are test-only references.
