#ifndef _INTEGER_SIGNAL_COLOR_LUT_OKLCH_SATURATION_h
#define _INTEGER_SIGNAL_COLOR_LUT_OKLCH_SATURATION_h

#include <stdint.h>

#if defined(ARDUINO_ARCH_AVR)
#include <avr/pgmspace.h>
#endif

namespace IntegerSignal
{
	namespace Oklch
	{
		namespace Lut
		{
			namespace Saturation
			{
				// CORDIC rotation angles in Q0.30 turns.
				static constexpr int32_t DirectionSteps[] PROGMEM = {
					536870912, 316933406, 167458907, 85004756, 42667331, 21354465,
					10679838, 5340245, 2670163, 1335087, 667544, 333772,
					166886, 83443, 41722, 20861, 10430, 5215, 2608, 1304,
					652, 326, 163, 81
				};
				static constexpr uint8_t DirectionStepCount = sizeof(DirectionSteps) / sizeof(DirectionSteps[0]);

				// Linear RGB matrix coefficients in Q24.
				static constexpr int32_t RgbRows[][3] PROGMEM = {
					{ 68396375, -55494192, 3875032 },
					{ -21280858, 43784464, -5726389 },
					{ -70399, -11801406, 28649021 }
				};
			}
		}
	}
}
#endif
