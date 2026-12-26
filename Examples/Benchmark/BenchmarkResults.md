# Benchmark results

## Color conversion benchmark

Select `BENCHMARK_COLOR_MODELS` in `Benchmark.ino` and open Serial at 115200 baud.
The benchmark compares HSV, OKLCH, Evenlab, and corrected Evenlch conversions in
both directions for RGB8, RGB10, and fractional RGB (UQ0.15). RGB values are
linear-light components.

Each row reports three consecutive batches of 64 varying inputs per format and
operation. The range is the smallest to largest batch average; `max` is the
largest individually timed sample across those batches. Times are in
microseconds. These are end-to-end harness timings, not isolated conversion
costs: they include input generation, dispatch, timing calls, and checksum work.
The sampled inputs and parameter ranges differ between models, so the results
are indicative rather than a comparison of identical colors or a guarantee of
worst-case execution time.

### Arduino Uno

- Measured 2026-12-26 on an Arduino Uno, `arduino:avr:uno` (16 MHz ATmega328P).
- Arduino AVR Boards core 1.8.8, Arduino CLI 1.6.0; only `BENCHMARK_COLOR_MODELS` selected.
- Sketch size: 26,524 bytes flash and 206 bytes static RAM.
- Timer granularity is 4 microseconds; serial checksum: `4090050612`.

| Conversion | RGB8 avg range / max (us) | RGB10 avg range / max (us) | RGB UQ0.15 avg range / max (us) |
| --- | ---: | ---: | ---: |
| RGB to HSV | 374-375 / 408 | 431-432 / 472 | 332-334 / 360 |
| HSV to RGB | 356-358 / 388 | 393-394 / 428 | 247-250 / 268 |
| RGB to OKLCH | 2321-2327 / 2500 | 2352-2355 / 2464 | 2231-2232 / 2344 |
| OKLCH to RGB | 1390-1393 / 1500 | 1422-1424 / 1532 | 1340-1343 / 1444 |
| RGB to Evenlab | 5750-5884 / 8204 | 5799-5950 / 7980 | 5710-5818 / 7644 |
| Evenlab to RGB | 1396-1404 / 1584 | 1434-1442 / 1616 | 1351-1359 / 1532 |
| RGB to Evenlch | 11275-11525 / 14188 | 11419-11591 / 13960 | 11268-11508 / 13908 |
| Evenlch to RGB | 3256-3275 / 3460 | 3294-3313 / 3500 | 3210-3230 / 3416 |

## Uno operations benchmark

Measured 2026-12-26 on an Arduino Uno at 16 MHz, with Arduino AVR Boards 1.8.8
and Arduino CLI 1.6.0. `BENCHMARK_OPERATIONS` used 7,834 bytes of flash and
200 bytes of static RAM. Each value is the average over 25,000 loop iterations,
in nanoseconds; `micros()` has 4-microsecond resolution on this board.

The mix loops use changing operand pairs and, for the proportional mix, a
cycling 8-bit scale. Timings include volatile accesses, operand updates and
loop overhead, so they are not isolated mix costs.

| Mix | 8-bit (ns) | 16-bit (ns) | 32-bit (ns) |
| --- | ---: | ---: | ---: |
| Linear 50/50 | 1,780 | 3,086 | 9,750 |
| Linear proportional | 14,906 | 45,964 | 118,474 |
| Power 50/50 | 2,022 | 6,481 | 35,653 |

Scale-up averages were 892 ns (8 to 16 bit), 1,702 ns (8 to 32), 7,235 ns
(8 to 64), 1,769 ns (16 to 32), 7,298 ns (16 to 64), and 6,862 ns
(32 to 64). Square-root averages were 7,057 ns (16-bit), 25,029 ns (32-bit),
and 280,466 ns (64-bit). These loops use the inputs in the sketch.
