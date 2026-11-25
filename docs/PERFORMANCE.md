# Performance and memory

Current API-level ESP32-S3 cycles: **NOT MEASURED**. Isolated library flash, static RAM, and stack usage: **NOT MEASURED**.

No complete-firmware or test-harness figure is presented as the library footprint. Runtime and memory behavior depend on each operation's input size and caller-provided arrays; no worst-case time or stack bounds are claimed here.

For future measurements, record the board/clock, exact compiler and optimization flags, input values, repetition count, and benchmark overhead. Keep results observable to prevent compiler elimination. Report minimum, median, and maximum cycles separately from measurement-loop cost. Measure library-only size by comparing otherwise-identical firmware builds; treat stack watermark as an observation rather than a proven bound.
