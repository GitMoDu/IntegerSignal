# Benchmark groups

`Benchmark.ino` runs the groups selected by the `BENCHMARK_GROUPS` compile-time
mask. The default on all boards is `BENCHMARK_COLOR_MODELS`, which includes
Evenlab and Evenlch and fits on an Uno. Change the selection in the sketch or
pass a compiler definition. Groups may be combined:

```cpp
#define BENCHMARK_GROUPS BENCHMARK_FRACTION
// #define BENCHMARK_GROUPS (BENCHMARK_OPERATIONS | BENCHMARK_TRIGONOMETRY)
// #define BENCHMARK_GROUPS BENCHMARK_ALL
```

| Group | Benchmarks |
| --- | --- |
| `BENCHMARK_FACTOR_SCALE` | Fixed-point scale factors |
| `BENCHMARK_FRACTION` | Signed and unsigned fixed-point fractions |
| `BENCHMARK_OPERATIONS` | Mix, scale up, square root |
| `BENCHMARK_TRIGONOMETRY` | Sine and tangent |
| `BENCHMARK_COLORS` | HSV and OKLCH RGB conversions |
| `BENCHMARK_OKLCH_SATURATION` | HSV, absolute OKLCH, relative and pastel saturation |
| `BENCHMARK_COLOR_MODELS` | HSV, OKLCH, Evenlab and Evenlch conversions across RGB formats |
| `BENCHMARK_FILTERS` | Filter interface, low-pass, EMA and DEMA |
| `BENCHMARK_CURVES` | Curve interface, signed, limit, scale, power, root and chained curves |
| `BENCHMARK_ALL` | All groups above |

Select individual groups when the combined sketch exceeds board flash. An
empty mask or a mask with unsupported bits fails compilation. Serial output at
115200 baud identifies the selected mask. Most results are average nanoseconds;
the saturation and color-model comparisons label their microsecond results and
timing overhead. These are measured loop timings, not guaranteed isolated
instruction costs. See [benchmark results](BenchmarkResults.md) for measured
values and methodology.
