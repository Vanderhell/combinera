# Performance

## ESP32-S3 validation run (2026-12-08)

All 25 enabled Combinera direct test programs passed on ESP32-S3 rev v0.2 at 240 MHz. The image was built using ESP-IDF 5.5.1, Xtensa GCC 14.2.0, and `-O3`.

The harness does not contain per-API cycle benchmarks or isolated library footprint measurements. Per-API cycles, library-only flash and static RAM, and stack maxima are **not measured**. The complete validation firmware image was 201,728 bytes and includes ESP-IDF runtime and test harness.
