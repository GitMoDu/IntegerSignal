#ifndef _OKLCH_SATURATION_TEST_h
#define _OKLCH_SATURATION_TEST_h

#include <IntegerSignal.h>
#include <math.h>

namespace IntegerSignal
{
	namespace Color
	{
		namespace Test
		{
			namespace OklchSaturation
			{
				using namespace FixedPoint::ScalarFraction;
				namespace Impl = Oklch::SaturationImplementation;

				struct reference_rgb_t { double red, green, blue; };

				static void RecordComponentError(const uint16_t actual, const uint16_t expected, uint16_t& maximumError)
				{
					const uint16_t difference = actual > expected ? actual - expected : expected - actual;
					if (difference > maximumError) maximumError = difference;
				}

				static reference_rgb_t Reference(const double lightness, const double chroma, const double radians)
				{
					const double a = chroma * cos(radians), b = chroma * sin(radians);
					double l = lightness + .3963377774 * a + .2158037573 * b;
					double m = lightness - .1055613458 * a - .0638541728 * b;
					double s = lightness - .0894841775 * a - 1.2914855480 * b;
					l = l * l * l; m = m * m * m; s = s * s * s;
					return { 4.0767416621 * l - 3.3077115913 * m + .2309699292 * s,
						-1.2684380046 * l + 2.6097574011 * m - .3413193965 * s,
						-.0041960863 * l - .7034186147 * m + 1.7076147010 * s };
				}

				static bool InReferenceGamut(const reference_rgb_t rgb)
				{
					return rgb.red >= 0 && rgb.red <= 1 && rgb.green >= 0 && rgb.green <= 1
						&& rgb.blue >= 0 && rgb.blue <= 1;
				}

				static double ReferenceExtremaLimit(double high, const double lightness, const double radians,
					const double wl, const double wm, const double ws)
				{
					const double cosine = cos(radians), sine = sin(radians);
					const double l = .3963377774 * cosine + .2158037573 * sine;
					const double m = -.1055613458 * cosine - .0638541728 * sine;
					const double s = -.0894841775 * cosine - 1.2914855480 * sine;
					const double a = 3 * (wl * l * l * l + wm * m * m * m + ws * s * s * s);
					const double b = 6 * (wl * l * l + wm * m * m + ws * s * s);
					const double c = 3 * (wl * l + wm * m + ws * s);
					const double discriminant = b * b - 4 * a * c;
					if (a != 0 && discriminant < 0) return high;
					if (a == 0 && b == 0) return high;
					for (uint8_t i = 0; i < 2; ++i)
					{
						const double root = a == 0 ? -c / b : (-b + (i == 0 ? -1 : 1) * sqrt(discriminant)) / (2 * a);
						const double chroma = lightness * root;
						if (chroma > 0 && chroma < high && !InReferenceGamut(Reference(lightness, chroma, radians))) high = chroma;
					}
					return high;
				}

				static double ReferenceChroma(const double lightness, const double radians, const bool pastel)
				{
					if (lightness == 0 || lightness == 1) return 0;
					double low = 0, high = lightness;
					if (!pastel)
					{
						high = ReferenceExtremaLimit(high, lightness, radians, 4.0767416621, -3.3077115913, .2309699292);
						high = ReferenceExtremaLimit(high, lightness, radians, -1.2684380046, 2.6097574011, -.3413193965);
						high = ReferenceExtremaLimit(high, lightness, radians, -.0041960863, -.7034186147, 1.7076147010);
					}
					for (uint8_t i = 0; i < 32; ++i)
					{
						const double middle = (low + high) * .5;
						bool inside;
						if (pastel)
						{
							const double t = middle / lightness;
							const double deviation = t * (6.625 + t * (8.75 + t * 3.875));
							inside = deviation <= 1 && lightness * lightness * lightness * (1 + deviation) <= 1;
						}
						else inside = InReferenceGamut(Reference(lightness, middle, radians));
						if (inside) low = middle; else high = middle;
					}
					return low;
				}

				static uint16_t ReferenceCode(const double channel, const uint16_t maximum)
				{
					return channel <= 0 ? 0 : channel >= 1 ? maximum : uint16_t(channel * maximum);
				}

				static bool Expect(const bool condition, const __FlashStringHelper* name)
				{
					if (!condition) { Serial.print(name); Serial.println(F(" FAILED.")); }
					return condition;
				}

				static bool CheckCase(const bool PASTEL, const uint16_t lightness, const uint16_t saturation, const uint16_t hue,
					uint16_t& maxError8, uint16_t& maxError10, uint16_t& maxErrorFraction)
				{
					bool pass = true;
					const auto rgb = PASTEL ? RgbFraction16::ColorOklchPastel(lightness, saturation, hue)
						: RgbFraction16::ColorOklchRelative(lightness, saturation, hue);
					const auto rgb8 = PASTEL ? Rgb8::ColorOklchPastel(lightness, saturation, hue)
						: Rgb8::ColorOklchRelative(lightness, saturation, hue);
					const auto rgb10 = PASTEL ? Rgb10::ColorOklchPastel(lightness, saturation, hue)
						: Rgb10::ColorOklchRelative(lightness, saturation, hue);
					pass &= Expect(Rgb8::Alpha(rgb8) == 255 && Rgb10::Alpha(rgb10) == 3, F("Saturation opaque alpha"));
					pass &= Expect(rgb.red <= 32768 && rgb.green <= 32768 && rgb.blue <= 32768, F("Saturation RGB range"));
					pass &= Expect(Rgb8::Red(rgb8) == Fraction(rgb.red, uint8_t(255))
						&& Rgb8::Green(rgb8) == Fraction(rgb.green, uint8_t(255))
						&& Rgb8::Blue(rgb8) == Fraction(rgb.blue, uint8_t(255)), F("Saturation RGB8 scaling"));
					pass &= Expect(Rgb10::Red(rgb10) == Fraction(rgb.red, uint16_t(1023))
						&& Rgb10::Green(rgb10) == Fraction(rgb.green, uint16_t(1023))
						&& Rgb10::Blue(rgb10) == Fraction(rgb.blue, uint16_t(1023)), F("Saturation RGB10 scaling"));
					if (lightness == 0 || lightness == 32768 || saturation == 0)
					{
						const uint16_t expected = lightness == 32768 ? 32768 : uint16_t((uint64_t(lightness) * lightness * lightness) >> 30);
						pass &= Expect(rgb.red == expected && rgb.green == expected && rgb.blue == expected, F("Saturation endpoints/neutral"));
						return pass;
					}
					const double L = lightness / 32768., radians = hue * (6.2831853071795864769 / 65536.);
					const double chroma = ReferenceChroma(L, radians, PASTEL);
					const reference_rgb_t reference = Reference(L, chroma * saturation / 32768., radians);
					RecordComponentError(rgb.red, ReferenceCode(reference.red, 32768), maxErrorFraction);
					RecordComponentError(rgb.green, ReferenceCode(reference.green, 32768), maxErrorFraction);
					RecordComponentError(rgb.blue, ReferenceCode(reference.blue, 32768), maxErrorFraction);
					RecordComponentError(Rgb8::Red(rgb8), ReferenceCode(reference.red, 255), maxError8);
					RecordComponentError(Rgb8::Green(rgb8), ReferenceCode(reference.green, 255), maxError8);
					RecordComponentError(Rgb8::Blue(rgb8), ReferenceCode(reference.blue, 255), maxError8);
					RecordComponentError(Rgb10::Red(rgb10), ReferenceCode(reference.red, 1023), maxError10);
					RecordComponentError(Rgb10::Green(rgb10), ReferenceCode(reference.green, 1023), maxError10);
					RecordComponentError(Rgb10::Blue(rgb10), ReferenceCode(reference.blue, 1023), maxError10);

					const uint32_t cube = Impl::LightnessCube(lightness);
					const auto direction = Impl::Direction(hue);
					const uint16_t maximum = PASTEL ? Impl::PastelRatio(cube) : Impl::RelativeRatio(cube, direction);
					const uint16_t ratio = Fraction(saturation, maximum);
					if (ratio != 0)
					{
						pass &= Expect(Impl::InGamut(Impl::NormalizedRgb(ratio, direction), cube), F("Saturation pre-clamp gamut"));
						pass &= Expect(InReferenceGamut(Reference(L, L * ratio / 32768., radians)), F("Saturation floating gamut"));
					}
					if (!PASTEL)
						pass &= Expect(fabs(maximum / 32768. - chroma / L) < .001, F("Relative boundary accuracy"));
					return pass;
				}

				static bool RunTests()
				{
					Serial.println(F("Starting OKLCH relative/pastel tests..."));
					bool pass = true;
					for (uint16_t lightness = 0; lightness <= 32768; ++lightness)
					{
						const uint32_t expected = uint32_t((uint64_t(lightness) * lightness * lightness) >> 14);
						if (Impl::LightnessCube(lightness) != expected)
						{
							pass = false;
							break;
						}
					}
					for (uint16_t ratio = 0; ratio <= 8192; ++ratio)
					{
						const int32_t t = int32_t(ratio) * 512;
						const int32_t expected = Impl::Multiply(t, 111149056 + Impl::Multiply(t, 146800640 + Impl::Multiply(t, 65011712)));
						if (Impl::PastelDeviation(ratio) != expected)
						{
							pass = false;
							break;
						}
					}
					Expect(pass, F("Fixed-point precision"));
					struct root_case_t { int32_t numerator, denominator; uint16_t expected; };
					static const root_case_t roots[] PROGMEM = {
						{ 0, 100000000, 1 },{ 1, -100000000, 1 },{ 4000, -100000000, 32768 },
						{ 99999999, 100000000, 32765 },{ 100000000, 100000000, 32766 },
						{ 100000001, 100000000, 32766 },{ 100004000, 100000000, 32768 },
						{ -50000000, -100000000, 16382 },{ 50000000, -100000000, 32768 },{ 1, 0, 32768 }
					};
					const Impl::polynomial_t outside = { 0, 0, 0, 0 };
					for (uint8_t i = 0; i < sizeof(roots) / sizeof(roots[0]); ++i)
					{
#if defined(ARDUINO_ARCH_AVR)
						const int32_t n = int32_t(pgm_read_dword(&roots[i].numerator));
						const int32_t d = int32_t(pgm_read_dword(&roots[i].denominator));
						const uint16_t expected = pgm_read_word(&roots[i].expected);
#else
						const int32_t n = roots[i].numerator, d = roots[i].denominator;
						const uint16_t expected = roots[i].expected;
#endif
						pass &= Expect(Impl::ConstrainAtRoot(32768, n, d, outside, INT32_MAX) == expected, F("Extrema root precision"));
					}
					uint16_t max8 = 0, max10 = 0, maxFraction = 0;
					const uint16_t levels[] = { 0, 128, 1024, 16384, 29491, 32767, 32768 };
					const uint16_t saturations[] = { 0, 1, 16384, 32767, 32768 };
					for (uint8_t hi = 0; hi < 18; ++hi)
					{
						const uint16_t hue = hi == 16 ? 65535 : hi == 17 ? 1 : uint16_t(uint32_t(hi) * 4096);
						for (uint8_t li = 0; li < 7; ++li)
							for (uint8_t si = 0; si < 5; ++si)
								for (uint8_t mode = 0; mode < 2; ++mode)
									pass &= CheckCase(mode != 0, levels[li], saturations[si], hue, max8, max10, maxFraction);
					}
					for (uint8_t mode = 0; mode < 2; ++mode)
					{
						pass &= CheckCase(mode != 0, 3029, 10908, 48093, max8, max10, maxFraction);
						pass &= CheckCase(mode != 0, 747, 26502, 48083, max8, max10, maxFraction);
						pass &= CheckCase(mode != 0, 10128, 29977, 48096, max8, max10, maxFraction);
						pass &= CheckCase(mode != 0, 7076, 32768, 48097, max8, max10, maxFraction);
						const auto zero = mode ? RgbFraction16::ColorOklchPastel(16384, 32768, 0) : RgbFraction16::ColorOklchRelative(16384, 32768, 0);
						const auto wrapped = mode ? RgbFraction16::ColorOklchPastel(16384, 32768, Trigonometry::GetAngle(360))
							: RgbFraction16::ColorOklchRelative(16384, 32768, Trigonometry::GetAngle(360));
						pass &= Expect(zero.red == wrapped.red && zero.green == wrapped.green && zero.blue == wrapped.blue, F("Saturation hue wrap"));
					}
					pass &= Expect(max8 <= 1 && max10 <= 1 && maxFraction <= 32, F("Saturation reference error limits"));
					Serial.print(F("Maximum reference error RGB8/RGB10/UQ0.15: "));
					Serial.print(max8); Serial.print('/'); Serial.print(max10); Serial.print('/'); Serial.println(maxFraction);
					Serial.println(pass ? F("OKLCH saturation tests PASSED.") : F("OKLCH saturation tests FAILED."));
					return pass;
				}

			}
		}
	}
}
#endif
