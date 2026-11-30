# ESP32-S3 result: `rm_lfsr64_step`

## Purpose and category

Advances a 64-bit right-shift Galois LFSR using fixed mask `0x800000000000000D`. Category: specialized non-security PRBS/test stimulus with a fixed recurrence.

## Device and build

- ESP32-S3 Xtensa LX7 at 240 MHz, COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Boot marker: `RMBOOT|candidate=143|build=20261029a`.
- Sketch footprint: 310,376 bytes flash and 22,192 bytes static RAM including Arduino runtime and harness; not primitive-only. No LFSR tables or dynamic allocation.

## Tests and results

- PASS: eight boundary/mixed values and all 64 uint64 one-hot inputs against an independent split-32-bit reference.
- PASS: 100,000 deterministic arbitrary 64-bit states; seed `0x524D0143`, checksum `1664872698`.
- PASS: 1,000,000 consecutive steps, each checked against the independent reference; final state `0xE01F8AB46AF925E2`.
- 10 batches of 100,000 calls: mean 31.66 cycles/step, range 31.65..31.67 cycles/step at 240 MHz.
- The full 64-bit state orbit was not enumerated.

## Raw serial result

```text
RMDEVICE|rm_lfsr64_step|PASS|boundaries=8|basis=64|random=100000|longrun=1000000|final=E01F8AB46AF925E2|checksum=1664872698|batch=100000|mean_cycles_x100=3166|min_cycles_x100=3165|max_cycles_x100=3167|cpu_mhz=240
```

## Use and limits

Useful for deterministic, repeatable 64-bit PRBS stimulus when endpoints require this exact tap convention. The sequence is linear and predictable, zero is absorbing, and the 64-bit orbit was not exhaustively proven on device. Use a reviewed PRNG for broader simulation and cryptographic randomness for security.
