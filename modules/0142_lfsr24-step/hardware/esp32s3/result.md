# ESP32-S3 result: `rm_lfsr24_step`

## Purpose and category

Advances a 24-bit right-shift Galois LFSR using feedback mask `0x80000D`. Category: specialized deterministic PRBS stimulus and fixed-sequence diagnostics.

## Device and build

- ESP32-S3 Xtensa LX7 at 240 MHz with 8 MiB OPI PSRAM enabled, COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Boot marker: `RMBOOT|candidate=142|build=20261029a`.
- Sketch footprint: 315,690 bytes flash and 22,636 bytes static RAM including runtime and harness; not primitive-only. Full-orbit test allocated a 2,097,152-byte bitmap in external PSRAM and freed it afterward.

## Tests and results

- PASS: every 24-bit input state, all 16,777,216 values, matched the transition reference; sweep time 7,201,631 us.
- PASS: full orbit from seed 1 visited every nonzero state once, returned to 1 after 16,777,215 steps, and had 8,388,608 set LSBs. Zero remained absorbing. Orbit time 15,147,216 us.
- PASS: 100,000 deterministic arbitrary 32-bit inputs matched the reference and confirmed high-bit discard.
- 10 batches of 100,000 transitions: mean 26.13 cycles/call (range 26.12..26.14) at 240 MHz.

## Raw serial result

```text
RMDEVICE|rm_lfsr24_step|PASS|domain=16777216|transition_checks=16777216|period=16777215|ones=8388608|random=100000|psram_bitmap=2097152|sweep_us=7201631|orbit_us=15147216|mean_cycles_x100=2613|min_cycles_x100=2612|max_cycles_x100=2614|cpu_mhz=240
```

## Use and limits

Useful for deterministic non-security PRBS stimulus where 24-bit state and this exact tap convention are required. It is predictable, zero is absorbing, and the fixed taps limit reuse; use a timer for ordinary scheduling or a reviewed PRNG for general simulation. Never use for cryptographic randomness.
