# Unit test groups

`UnitTests.ino` selects tests at compile time with `UNIT_TEST_GROUPS`. Edit the
selection in the sketch or pass it as a compiler definition. For example:

```cpp
#define UNIT_TEST_GROUPS UNIT_TEST_EVENLAB
// Or combine groups if the board has enough flash:
// #define UNIT_TEST_GROUPS (UNIT_TEST_SINE | UNIT_TEST_TANGENT)
// #define UNIT_TEST_GROUPS UNIT_TEST_ALL
```

Available groups:

| Group | Tests |
| --- | --- |
| `UNIT_TEST_CORE` | Type traits, operations, integer size |
| `UNIT_TEST_BITSCALE` | Bit scaling |
| `UNIT_TEST_SQRT` | Integer square root |
| `UNIT_TEST_FACTOR_SCALE` | Fixed-point scale factors |
| `UNIT_TEST_FRACTION` | Fixed-point fractions |
| `UNIT_TEST_SINE` | Sine |
| `UNIT_TEST_TANGENT` | Tangent |
| `UNIT_TEST_LOWPASS` | Low-pass filter |
| `UNIT_TEST_EMA` | EMA filter |
| `UNIT_TEST_DEMA` | DEMA filter |
| `UNIT_TEST_FILTER_WRAPPERS` | Signed and strength filter wrappers |
| `UNIT_TEST_CURVES` | Linear interpolation curve |
| `UNIT_TEST_COLOR` | RGB, HSV and OKLCH color tests |
| `UNIT_TEST_OKLCH_SATURATION` | OKLCH relative and pastel saturation |
| `UNIT_TEST_EVENLAB` | Integer-only Evenlab and Evenlch regression tests |
| `UNIT_TEST_EVENLAB_REFERENCE` | Evenlab and Evenlch sweeps against a floating-point reference |
| `UNIT_TEST_ALL` | All groups above |

Long-running exhaustive tests are disabled by default, including with
`UNIT_TEST_ALL`. Define `EXHAUSTIVE_UNIT_TESTS` to run the additional exhaustive
checks for selected `UNIT_TEST_SQRT`, `UNIT_TEST_FACTOR_SCALE`, and
`UNIT_TEST_FRACTION` groups after the selected regular tests pass. The square
root and fraction checks each perform billions of iterations and can take a very
long time. Some regular tests already exhaust small input ranges; bit scaling's
exhaustive checks always run as part of its regular group and are not repeated.
On the Uno, the exhaustive factor-scale and fraction builds exceed flash capacity;
use a larger board for those builds.

The floating-point reference is test code only; the library remains integer-only.
On AVR, `double` has float precision, so reference precision is platform-dependent.
The reference group may need a separate build from `UNIT_TEST_EVENLAB` on boards
with limited flash.

A board may not have enough flash for all groups or every combination. Choose
individual groups and run multiple builds on constrained targets. A zero mask
or mask with unsupported bits is rejected at compile time. Serial output shows
the selected mask and reports only the selected tests.
