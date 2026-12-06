#ifndef _OKLCH_SATURATION_BENCHMARK_h
#define _OKLCH_SATURATION_BENCHMARK_h

#include <IntegerSignal.h>

namespace IntegerSignal
{
	namespace Color
	{
		namespace Benchmark
		{
			static volatile uint32_t OklchSaturationSink = 0;

			template<uint8_t MODE, uint8_t FORMAT>
			static uint32_t OklchSaturationCall(const uint16_t lightness, const uint16_t saturation, const uint16_t hue)
			{
				if (FORMAT == 8)
				{
					if (MODE == 0) return Rgb8::ColorHsv(hue, saturation == 32768 ? 255 : uint8_t(saturation >> 7),
						lightness == 32768 ? 255 : uint8_t(lightness >> 7));
					if (MODE == 1) return Rgb8::ColorOklch(lightness, saturation >> 2, hue);
					if (MODE == 2) return Rgb8::ColorOklchRelative(lightness, saturation, hue);
					return Rgb8::ColorOklchPastel(lightness, saturation, hue);
				}
				if (FORMAT == 10)
				{
					if (MODE == 0) return Rgb10::ColorHsv(hue, saturation == 32768 ? 255 : uint8_t(saturation >> 7),
						lightness == 32768 ? 255 : uint8_t(lightness >> 7));
					if (MODE == 1) return Rgb10::ColorOklch(lightness, saturation >> 2, hue);
					if (MODE == 2) return Rgb10::ColorOklchRelative(lightness, saturation, hue);
					return Rgb10::ColorOklchPastel(lightness, saturation, hue);
				}
				const auto rgb = MODE == 0 ? RgbFraction16::ColorHsv(hue, saturation, lightness)
					: MODE == 1 ? RgbFraction16::ColorOklch(lightness, saturation >> 2, hue)
					: MODE == 2 ? RgbFraction16::ColorOklchRelative(lightness, saturation, hue)
					: RgbFraction16::ColorOklchPastel(lightness, saturation, hue);
				return rgb.red + uint32_t(rgb.green) * 3 + uint32_t(rgb.blue) * 7;
			}

			static void OklchSaturationSample(const uint8_t mode, const uint8_t format,
				uint32_t(*operation)(uint16_t, uint16_t, uint16_t))
			{
				static constexpr uint16_t Count = 64;
				uint32_t minimumAverage = UINT32_MAX, maximumAverage = 0, worstCall = 0;
				volatile uint16_t input = 0;
				for (uint8_t run = 0; run < 3; ++run)
				{
					uint32_t checksum = 0;
					const uint32_t start = micros();
					for (uint16_t i = 0; i < Count; ++i)
					{
						const uint16_t j = input++;
						uint16_t L = uint16_t(1024 + (uint32_t(j) * 499) % 30721);
						uint16_t S = uint16_t(1 + (uint32_t(j) * 997) % 32768);
						if (i < 5)
						{
							L = i == 0 ? 0 : i == 1 ? 32768 : i == 2 ? 16384 : i == 3 ? 512 : 32767;
							S = i == 2 ? 0 : 32768;
						}
						const uint32_t before = micros();
						checksum += operation(L, S, uint16_t(uint32_t(j) * 7919));
						const uint32_t elapsed = micros() - before;
						if (elapsed > worstCall) worstCall = elapsed;
					}
					const uint32_t average = (micros() - start) / Count;
					OklchSaturationSink ^= checksum;
					if (average < minimumAverage) minimumAverage = average;
					if (average > maximumAverage) maximumAverage = average;
				}
				Serial.print(F("mode=")); Serial.print(mode); Serial.print(F(" RGB")); Serial.print(format);
				Serial.print(F(" average_us=")); Serial.print(minimumAverage); Serial.print('-'); Serial.print(maximumAverage);
				Serial.print(F(" max_sampled_call_us=")); Serial.println(worstCall);
			}

			static void OklchSaturation()
			{
				Serial.println(F("Color benchmark: 0=HSV 1=absolute 2=relative 3=pastel; us includes timing/checksum overhead"));
				Serial.println(F("3 x 64 calls: 59 varying + black/white/neutral/dark/near-white per run"));
				OklchSaturationSample(0, 8, OklchSaturationCall<0, 8>); OklchSaturationSample(0, 10, OklchSaturationCall<0, 10>); OklchSaturationSample(0, 15, OklchSaturationCall<0, 15>);
				OklchSaturationSample(1, 8, OklchSaturationCall<1, 8>); OklchSaturationSample(1, 10, OklchSaturationCall<1, 10>); OklchSaturationSample(1, 15, OklchSaturationCall<1, 15>);
				OklchSaturationSample(2, 8, OklchSaturationCall<2, 8>); OklchSaturationSample(2, 10, OklchSaturationCall<2, 10>); OklchSaturationSample(2, 15, OklchSaturationCall<2, 15>);
				OklchSaturationSample(3, 8, OklchSaturationCall<3, 8>); OklchSaturationSample(3, 10, OklchSaturationCall<3, 10>); OklchSaturationSample(3, 15, OklchSaturationCall<3, 15>);
				Serial.print(F("Benchmark checksum: ")); Serial.println(OklchSaturationSink);
			}
		}
	}
}
#endif
