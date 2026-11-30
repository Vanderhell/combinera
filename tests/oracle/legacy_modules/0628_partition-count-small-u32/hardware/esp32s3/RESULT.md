# ESP32-S3 validation: rm_partition_count_small_u32

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Returns the exact number `p(n)` of unordered partitions of a nonnegative integer into positive parts, for `n` from 0 through 127. Repeated parts are allowed, order is ignored, and `p(0)=1`. Category: exact integer combinatorics / counting. The API is stateless, allocates no heap, uses a 128-element `uint32_t` local DP array, and leaves output unchanged on null or out-of-range failure.

## Device validation

- Compared all 128 supported inputs against an independent generalized-pentagonal-number recurrence using signed 64-bit reference values: PASS.
- Verified the increasing reference sequence and boundary `p(127)=3,913,864,295`; rejected `n=128`, `UINT32_MAX`, and a null output pointer, preserving the output sentinel for invalid ranges: PASS.
- Checked 10,000 seeded full-width invalid values and 100 repeated calls at maximum supported input: PASS.
- A Python generalized-pentagonal oracle compared every one of the 128 transmitted device results: PASS.
- The device computation suite took 37,707 microseconds. This excludes the separate serial result dump and timing sample.
- Host GCC C11 smoke test and the candidate's exhaustive Python test passed. The existing candidate research tests compare the full legal domain to an independent generalized-pentagonal reference and include 100,000 seeded full-width inputs.

## Timing and footprint

At `n=127`, the 100-call ESP32-S3 cycle-counter sample measured 59,429 cycles per DP call, about 248 microseconds at 240 MHz. A precomputed 128-entry lookup measured 5.47 cycles per access, about 23 nanoseconds; it uses 512 bytes of table storage and requires precomputation or generated constants. The DP therefore saves table ROM at a material runtime cost. The experiment's independent pentagonal recurrence is a correctness oracle, not the lookup alternative.

The full test firmware used 310,820 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget. These figures include the serial harness and reference machinery. Candidate host evidence reports 112 bytes of text, 104 bytes of object data, and a 528-byte static stack frame for the implementation; this local stack footprint matters on small MCUs. The ELF section totals (text 219,091, data 91,761, BSS 583,432 bytes) include platform/runtime sections and are not candidate-only size.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. Flash verification hashes passed. The C header copy adds C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, Clang-cl, ASan, and UBSan were unavailable in the recorded experiment environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for occasional exact counts in a small bounded allocation planner, firmware diagnostic, or configuration tool when a 528-byte stack frame and up to about 248 microseconds per worst-case query are acceptable, and saving a 512-byte lookup table matters. It is specialized because this is a narrow combinatorial operation with a deliberately small domain.

Not useful for frequent queries, interrupt or tight control-loop paths, stack-constrained MCUs, `n>127`, or systems needing counts beyond `uint32_t`. A precomputed table is much faster when 512 bytes of ROM is available. Ordered compositions are a different problem and are not interchangeable with partitions.

## Artifacts

`esp32s3.ino` contains the device exhaustive, invalid-input, repeated-maximum, independent-reference, and timing checks. `verify_device.py` reads all device values after a host `DUMP` request and compares them to Python's independent generalized-pentagonal recurrence. `tests/host_smoke.c` contains targeted endpoint checks; `roundmath/` contains the C/C++-compatible experimental header copy. This result supplements the disposition in `docs/result.md`; it does not promote the specialized primitive to production.
