# ESP32-S3 device result: `rm_szudzik_pair_u32`

## Purpose and category

Specialized coordinate encoding under the Szudzik convention: `x*x+x+y` when `x>=y`, otherwise `y*y+x`. Returns an exact `uint32_t` index only when representable; failure leaves output unchanged.

## Board and build

- ESP32-S3 Xtensa LX7 at 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,396 bytes flash and 30,384 bytes static RAM. Static RAM includes the 8 KiB bitset used to verify exhaustive 8-bit-domain bijection, plus Arduino runtime/harness; not primitive-only.

## Device checks

- `(0,0)`, order transitions `(1,0)` / `(0,1)`, exact maximum `(65535,65535) == UINT32_MAX`, first square overflow cases `(65536,0)` / `(0,65536)`, full-width coordinates, null output, and failure output preservation.
- Exhaustive all 65,536 coordinate pairs in `[0,255]^2`, compared to the independent `uint64_t` piecewise formula. An 8 KiB bitset established each index 0..65,535 occurs exactly once.
- 1,000,000 deterministic full-width random pairs (mostly overflow) and 1,000,000 accepted random pairs constrained to 16-bit coordinates, seed `0x524D0120`.
- Result: PASS; checksum `3905375230`.
- Alternating `(123,456)` and `(65535,65535)`: 25 batches of 10,000 calls; mean 5,376 cycles/batch or 53.76 cycles/call, range 53.73–53.84 cycles/call.
- Stress timing includes oracle and bijection-related test overhead; batch timing measures the pair operation.

## Raw serial result

```text
RMDEVICE|rm_szudzik_pair_u32|PASS|stress=1000000|valid_random=1000000|exhaustive=65536|checksum=3905375230|stress_cycles=150087092|batch=10000|min_cycles_x100=5373|mean_cycles_x100=5376|max_cycles_x100=5384|cpu_mhz=240
```

## Use and limitations

Useful when an existing protocol, persisted index, or hardware format mandates Szudzik's exact pair ordering. For new firmware data, fixed coordinate bounds usually make bit packing easier to decode; ordinary structs are clearer when compactness is not required. Only pairs whose encoded value fits `uint32_t` are supported.
