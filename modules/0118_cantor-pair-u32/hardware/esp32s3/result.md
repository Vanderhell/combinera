# ESP32-S3 device result: `rm_cantor_pair_u32`

## Purpose and category

Specialized coordinate indexing: maps an ordered nonnegative `(x,y)` pair to the Cantor diagonal index `(x+y)(x+y+1)/2 + y`, accepting only results that fit `uint32_t`. Failure leaves output unchanged.

## Board and build

- ESP32-S3 Xtensa LX7 at 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation, not production-integrated.
- Sketch footprint: 310,396 bytes flash / 22,192 bytes static RAM including runtime, oracle, and test harness; not primitive-only.

## Device checks

- `(0,0)`, `(1,0)`, `(0,1)`, exact maximum `(55607,37074)`, adjacent out-of-range `(55608,37074)`, sum 92,682, full-width inputs, null output, and output preservation.
- Exhaustive 65,536 pairs in `[0,255]^2`, exact formula comparison, and injectivity checks against swapped coordinates.
- 1,000,000 deterministic full-width random pairs (mostly rejected by range), plus 1,000,000 deterministic pairs constrained inside the accepted sum range; seed `0x524D0118`.
- Independent oracle sums in `uint64_t`, evaluates the direct triangular formula, and enforces `UINT32_MAX` without reproducing the candidate's factor-halving implementation.
- Result: PASS; checksum `503288626`.
- Alternating `(1000,2000)` and maximum accepted boundary `(55607,37074)`: 25 batches of 10,000; mean 5,578 cycles per batch or 55.78 cycles/call, range 55.74–55.84 cycles/call.
- Stress-cycle count includes oracle and property checks; the dedicated batch times the pairing call.

## Raw serial result

```text
RMDEVICE|rm_cantor_pair_u32|PASS|stress=1000000|valid_random=1000000|exhaustive=65536|checksum=503288626|stress_cycles=127150306|batch=10000|min_cycles_x100=5574|mean_cycles_x100=5578|max_cycles_x100=5584|cpu_mhz=240
```

## Use and limitations

Useful for dense indexing of bounded triangular/symmetric tables where a one-way pair-to-index mapping is desired. Rectangular coordinate bounds are better served by bit packing, and if decoding is required consider the inverse search cost. Accepted coordinate sums are bounded; this is not a full-width pair encoding.
