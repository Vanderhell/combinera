# ESP32-S3 device result: `rm_cantor_unpair_u32`

## Purpose and category

Specialized coordinate decoding inverts the Cantor pairing index, returning the unique `(x,y)` satisfying `z = T(x+y)+y`. Every `uint32_t` index is valid. Null or aliased output pointers are rejected without writes.

## Board and build

- ESP32-S3 Xtensa LX7, 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,404 bytes flash and 22,192 bytes static RAM including runtime, independent square-root oracle, and test harness; not primitive-only.

## Device checks

- Indices 0, 1, 2 and `UINT32_MAX`; null and aliased output pointer preservation.
- Exhaustive indices 0..65,535, checking coordinates against an independent inverse derived from integer square root of `8z+1` and verifying the exact Cantor identity.
- 1,000,000 deterministic full-width indices, seed `0x524D0119`, differentially checked against the independent integer-square-root oracle.
- Result: PASS; checksum `95782`.
- Alternating index 0 and `UINT32_MAX`: 25 batches of 10,000 calls; mean 35,182 cycles per batch or 351.82 cycles/call, range 351.74–351.91 cycles/call.
- Stress timing includes the integer-square-root oracle and identity check; batch timing measures the unpair function.

## Raw serial result

```text
RMDEVICE|rm_cantor_unpair_u32|PASS|stress=1000000|exhaustive=65536|checksum=95782|stress_cycles=1356084669|batch=10000|min_cycles_x100=35174|mean_cycles_x100=35182|max_cycles_x100=35191|cpu_mhz=240
```

## Use and limitations

Useful when decoding an established Cantor-indexed ID back to a bounded coordinate pair. Directly retaining coordinates or using a fixed-width packed format is simpler and faster when the representation is under application control. Search and integer arithmetic cost more than direct addressing; this is not an inverse of arbitrary full-width coordinate pairs.
