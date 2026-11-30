# ESP32-S3 result: `rm_lfsr8_step`

## Purpose and category

Advances an 8-bit right-shift Galois LFSR using the fixed feedback mask `0xB8`. Category: specialized deterministic stimulus and sequence generation.

## Device and build

- ESP32-S3 Xtensa LX7 at 240 MHz, COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Boot marker: `RMBOOT|candidate=141|build=20261029a`.
- Sketch footprint: 310,280 bytes flash and 22,192 bytes static RAM including Arduino runtime, cycle bitmap, and harness; not primitive-only. The transition routine itself has no lookup table or hidden state.

## Tests and results

- PASS: all 256 states matched an independent bit-equation reference.
- PASS: seed 1 traversed all 255 nonzero states exactly once and returned to 1; 128 of the states had LSB set. Zero remained at zero.
- PASS: 1,000,000 consecutive calls matched the reference transition and ended at state 146; checksum `2994507441`.
- 10 batches of 100,000 transitions: mean 26.13 cycles/step, range 26.12..26.13 cycles/step at 240 MHz.

## Raw serial result

```text
RMDEVICE|rm_lfsr8_step|PASS|exhaustive=256|period=255|ones=128|longrun=1000000|longrun_final=146|checksum=2994507441|batch=100000|mean_cycles_x100=2613|min_cycles_x100=2612|max_cycles_x100=2613|cpu_mhz=240
```

## Use and limits

Useful for small repeatable non-security stimulus sequences and hardware-compatible test vectors. The fixed 8-bit polynomial and 255-state period are narrow, zero never recovers, and the sequence is linear/predictable; use a timer/counter for ordinary scheduling or a reviewed PRNG for broader simulation needs. Never use it for cryptographic randomness.
