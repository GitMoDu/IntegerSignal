#ifndef _INTEGER_SIGNAL_COLOR_LUT_OKLCH_CORDIC_h
#define _INTEGER_SIGNAL_COLOR_LUT_OKLCH_CORDIC_h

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
			namespace Cordic
			{
				static constexpr uint16_t AngleSteps[]
#if defined(ARDUINO_ARCH_AVR)
					PROGMEM
#endif
					= { 8192, 4836, 2555, 1297, 651, 326, 163, 81, 41, 20, 10, 5, 3, 1, 1 };
				static constexpr uint8_t AngleStepCount = sizeof(AngleSteps) / sizeof(AngleSteps[0]);

				static inline uint16_t AngleStep(const uint8_t index)
				{
#if defined(ARDUINO_ARCH_AVR)
					return pgm_read_word(&AngleSteps[index]);
#else
					return AngleSteps[index];
#endif
				}
			}
		}
	}
}

#endif
