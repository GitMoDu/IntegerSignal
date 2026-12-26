#ifndef _INTEGER_SIGNAL_COLOR_MODEL_BENCHMARK_h
#define _INTEGER_SIGNAL_COLOR_MODEL_BENCHMARK_h

#include <Arduino.h>
#include <IntegerSignal.h>

namespace IntegerSignal
{
	namespace Color
	{
		namespace Benchmark
		{
			namespace ColorModels
			{
				static volatile uint32_t sink = 0;

				static uint32_t Sample(const uint8_t format, const uint8_t mode, const uint16_t i)
				{
					const uint16_t r = uint16_t((uint32_t(i) * 5119u) % 32769u);
					const uint16_t g = uint16_t((uint32_t(i) * 9011u) % 32769u);
					const uint16_t b = uint16_t((uint32_t(i) * 13001u) % 32769u);
					const uint16_t l = uint16_t((uint32_t(i) * 499u) % 32769u);
					const uint16_t c = uint16_t((uint32_t(i) * 127u) % 8193u);
					const uint16_t h = uint16_t(uint32_t(i) * 7919u);
					const Evenlab::evenlab_t lab = { l, int16_t(int32_t(c) - 4096), int16_t(int32_t(c) / 2 - 2048) };
					Oklch::oklch_t ok;
					Evenlab::evenlab_t even;
					Evenlab::evenlch_t lch;
					if (format == 8)
					{
						const auto rgb = Rgb8::Color(uint8_t((uint32_t(r) * 255) >> 15),
							uint8_t((uint32_t(g) * 255) >> 15), uint8_t((uint32_t(b) * 255) >> 15));
						if (mode == 0) ok = Rgb8::ToOklch(rgb);
						else if (mode == 1) return Rgb8::ColorOklch(l, c, h);
						else if (mode == 2) even = Rgb8::ToEvenlab(rgb);
						else if (mode == 3) return Rgb8::ColorEvenlab(lab);
						else if (mode == 4) lch = Rgb8::ToEvenlch(rgb);
						else if (mode == 5) return Rgb8::ColorEvenlch(l, c, h);
						else if (mode == 6)
						{
							const auto hsv = Rgb8::ToHsv(rgb);
							return uint32_t(hsv.hue) + hsv.saturation + hsv.value;
						}
						else return Rgb8::ColorHsv(h, uint8_t((uint32_t(c) * 255) / 8192), uint8_t((uint32_t(l) * 255) >> 15));
					}
					else if (format == 10)
					{
						const auto rgb = Rgb10::Color(uint16_t((uint32_t(r) * 1023) >> 15),
							uint16_t((uint32_t(g) * 1023) >> 15), uint16_t((uint32_t(b) * 1023) >> 15));
						if (mode == 0) ok = Rgb10::ToOklch(rgb);
						else if (mode == 1) return Rgb10::ColorOklch(l, c, h);
						else if (mode == 2) even = Rgb10::ToEvenlab(rgb);
						else if (mode == 3) return Rgb10::ColorEvenlab(lab);
						else if (mode == 4) lch = Rgb10::ToEvenlch(rgb);
						else if (mode == 5) return Rgb10::ColorEvenlch(l, c, h);
						else if (mode == 6)
						{
							const auto hsv = Rgb10::ToHsv(rgb);
							return uint32_t(hsv.hue) + hsv.saturation + hsv.value;
						}
						else return Rgb10::ColorHsv(h, uint8_t((uint32_t(c) * 255) / 8192), uint8_t((uint32_t(l) * 255) >> 15));
					}
					else
					{
						const auto rgb = RgbFraction16::Color(r, g, b);
						if (mode == 0) ok = RgbFraction16::ToOklch(rgb);
						else if (mode == 2) even = RgbFraction16::ToEvenlab(rgb);
						else if (mode == 4) lch = RgbFraction16::ToEvenlch(rgb);
						else if (mode == 6)
						{
							const auto hsv = RgbFraction16::ToHsv(rgb);
							return uint32_t(hsv.hue) + hsv.saturation + hsv.value;
						}
						else
						{
							const auto output = mode == 1 ? RgbFraction16::ColorOklch(l, c, h)
								: mode == 3 ? RgbFraction16::ColorEvenlab(lab)
								: mode == 5 ? RgbFraction16::ColorEvenlch(l, c, h) : RgbFraction16::ColorHsv(h, uint16_t(c * 4u), l);
							return uint32_t(output.red) + uint32_t(output.green) * 3 + uint32_t(output.blue) * 7;
						}
					}
					if (mode == 0) return uint32_t(ok.lightness) + ok.chroma + ok.hue;
					if (mode == 2) return uint32_t(even.lightness) + uint16_t(even.a) + uint16_t(even.b);
					return uint32_t(lch.lightness) + lch.chroma + lch.hue;
				}

				static void Run(const uint8_t format, const uint8_t mode)
				{
					static constexpr uint16_t Count = 64;
					uint32_t minimum = UINT32_MAX, maximum = 0, worst = 0;
					volatile uint16_t input = 0;
					for (uint8_t run = 0; run < 3; ++run)
					{
						uint32_t checksum = 0;
						const uint32_t start = micros();
						for (uint16_t i = 0; i < Count; ++i)
						{
							const uint16_t sample = input++;
							const uint32_t before = micros();
							checksum += Sample(format, mode, sample);
							const uint32_t elapsed = micros() - before;
							if (elapsed > worst) worst = elapsed;
						}
						const uint32_t average = (micros() - start) / Count;
						sink ^= checksum;
						if (average < minimum) minimum = average;
						if (average > maximum) maximum = average;
					}
					Serial.print(F("RGB")); Serial.print(format); Serial.print(F(" mode=")); Serial.print(mode);
					Serial.print(F(" avg_us=")); Serial.print(minimum); Serial.print('-'); Serial.print(maximum);
					Serial.print(F(" max_us=")); Serial.println(worst);
				}

				static void RunAll()
				{
					sink = 0;
					Serial.println(F("Linear RGB: 0=to OKLCH 1=from OKLCH 2=to Evenlab 3=from Evenlab 4=to Evenlch 5=from Evenlch 6=to HSV 7=from HSV"));
					Serial.println(F("RGB15 is UQ0.15; 3 x 64 varying inputs; timings include input, dispatch, timing and checksum overhead"));
					for (uint8_t mode = 0; mode < 8; ++mode)
					{
						Run(8, mode);
						Run(10, mode);
						Run(15, mode);
					}
					Serial.print(F("checksum=")); Serial.println(sink);
				}
			}
		}
	}
}
#endif
