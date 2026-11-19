# ESP32-S3 result: `rm_lfsr_reverse_step_u32`

## Purpose and category

Recovers the previous state of a right-shift Galois LFSR when the feedback mask has bit 31 set, making the 32-bit transition invertible. Category: specialized reversible PRBS sequencing and diagnostics.

## Device and build

- ESP32-S3 Xtensa LX7 at 240 MHz, COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Boot marker: `RMBOOT|candidate=145|build=20261029a`.
- Sketch footprint: 310,428 bytes flash and 22,192 bytes static RAM including runtime, oracle, and harness; not primitive-only. Production inverse uses fixed scalar operations.

## Tests and results

- PASS: 65,536 exhaustive low-byte-state / valid-mask forward-then-reverse cases.
- PASS: 100,000 seeded arbitrary next states with invertible masks against an independent two-candidate inverse oracle; each result forwarded back to its input.
- PASS: 100,000 masks with the high bit clear rejected without modifying output.
- PASS: for every one of 256 low-byte noninvertible masks, two distinct prior states were constructed with the same forward result.
- 10 batches of 100,000 calls: mean 40.20 cycles/call (40.19..40.20) at 240 MHz.
- Deterministic checksum: `1445666175`.

## Raw serial result

```text
RMDEVICE|rm_lfsr_reverse_step_u32|PASS|exhaustive=65536|valid_random=100000|invalid_random=100000|nonunique_masks=256|checksum=1445666175|batch=100000|mean_cycles_x100=4020|min_cycles_x100=4019|max_cycles_x100=4020|cpu_mhz=240
```

## Use and limits

Use only when the feedback mask's highest bit is set and the exact right-shift Galois convention is shared. Other masks lose information and have multiple predecessors. This only reverses one step and does not validate the polynomial's period; LFSRs remain predictable and non-cryptographic.
