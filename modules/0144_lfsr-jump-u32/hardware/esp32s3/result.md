# ESP32-S3 result: `rm_lfsr_jump_u32`

## Purpose and category

Advances an arbitrary 32-bit right-shift Galois LFSR by a runtime-specified number of steps using a GF(2) matrix exponentiation. Category: specialized PRBS stream alignment and deterministic test-sequence fast-forwarding.

## Device and build

- ESP32-S3 Xtensa LX7 at 240 MHz, COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Boot marker: `RMBOOT|candidate=144|build=20261029a`.
- Sketch footprint: 311,004 bytes flash and 22,192 bytes static RAM including Arduino runtime, 12 reference vectors, and harness; not primitive-only. The implementation allocates two local 32-entry `uint32_t` matrices (256 bytes), with host compiler stack evidence of 288 bytes including bookkeeping.

## Tests and results

- PASS: 65,536 exhaustive cases (all 256 low-byte states × counts 0..255) for mask `0xB8`, compared to direct stepping.
- PASS: 1,048,576 low-byte mask/state/count sweep cases: all 256 masks, all 256 states, and counts 0..15.
- PASS: 20,000 deterministic full-width state/mask cases with counts 0..512 against direct stepping.
- PASS: 12 vectors from the independent Python matrix oracle, including counts `0x7FFFFFFF`, `0x80000000`, `0xFFFFFFFF`, and degenerate masks.
- PASS: 2,467 randomized composition identities where `a + b` fit in `uint32_t`.
- Five 1,000,000-step trials: direct recurrence averaged 6,026,382 cycles (~25.11 ms); matrix jump averaged 67,061 cycles (~0.279 ms), or 89.86× faster. Direct range: 6,026,107..6,027,153 cycles. Jump range: 66,719..67,846 cycles.
- Deterministic output checksum: `661757029`.

## Raw serial result

```text
RMDEVICE|rm_lfsr_jump_u32|PASS|exhaustive=65536|mask_sweep=1048576|random=20000|vectors=12|composition=2467|checksum=661757029|bench_steps=1000000|bench_runs=5|direct_mean=6026382|direct_min=6026107|direct_max=6027153|jump_mean=67061|jump_min=66719|jump_max=67846|speedup_x100=8986|cpu_mhz=240
```

## Use and limits

Use when firmware must resume or align an LFSR/PRBS state far ahead in a stream. For short distances direct stepping is simpler and often faster; for long skips the measured jump is substantially faster. It consumes about 256 bytes of local matrix storage and supports only a `uint32_t` step count. It remains linear and predictable, so it is not cryptographic.
