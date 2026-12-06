#ifndef _INTEGER_SIGNAL_COLOR_OKLCH_SATURATION_h
#define _INTEGER_SIGNAL_COLOR_OKLCH_SATURATION_h

#include "Oklch.h"
#include "Lut/OklchSaturationLut.h"

namespace IntegerSignal
{
	namespace Oklch
	{
		namespace SaturationImplementation
		{
			static constexpr int32_t UNIT = 16777216;
			static constexpr int32_t GAMUT_MARGIN = 512;

			struct direction_t
			{
				int32_t cosine;
				int32_t sine;
			};

			struct rgb_t
			{
				int32_t red;
				int32_t green;
				int32_t blue;
			};

			static inline direction_t Direction(const Trigonometry::angle_t hue)
			{
				// Q0.30 rotation avoids a LUT-dependent gamut error at full saturation.
				int32_t x = 652032874;
				int32_t y = 0;
				int32_t angle = int32_t(hue & 16383) * 65536L;
				for (uint8_t i = 0; i < Lut::Saturation::DirectionStepCount; ++i)
				{
#if defined(ARDUINO_ARCH_AVR)
					const int32_t step = int32_t(pgm_read_dword(&Lut::Saturation::DirectionSteps[i]));
#else
					const int32_t step = Lut::Saturation::DirectionSteps[i];
#endif
					const int32_t previousX = x;
					if (angle >= 0)
					{
						x -= y >> i;
						y += previousX >> i;
						angle -= step;
					}
					else
					{
						x += y >> i;
						y -= previousX >> i;
						angle += step;
					}
				}
				switch (hue >> 14)
				{
				case 0: return { x, y };
				case 1: return { -y, x };
				case 2: return { -x, -y };
				default: return { y, -x };
				}
			}

			static inline int32_t Multiply(const int32_t a, const int32_t b)
			{
				return int32_t((int64_t(a) * b) >> 24);
			}

			static inline int32_t Matrix(const int32_t x, const int32_t y, const int32_t z,
				const int32_t a, const int32_t b, const int32_t c)
			{
				return int32_t((int64_t(x) * a + int64_t(y) * b + int64_t(z) * c) >> 24);
			}

			static inline rgb_t NormalizedRgb(const ufraction16_t ratio, const direction_t direction)
			{
				const int32_t a = int32_t((int64_t(ratio) * direction.cosine) >> 21);
				const int32_t b = int32_t((int64_t(ratio) * direction.sine) >> 21);
				int32_t l = UNIT + Matrix(a, b, 0, 6649445, 3620586, 0);
				int32_t m = UNIT + Matrix(a, b, 0, -1771025, -1071295, 0);
				int32_t s = UNIT + Matrix(a, b, 0, -1501295, -21667532, 0);
				l = Multiply(Multiply(l, l), l);
				m = Multiply(Multiply(m, m), m);
				s = Multiply(Multiply(s, s), s);
				return {
					Matrix(l, m, s, 68396375, -55494192, 3875032),
					Matrix(l, m, s, -21280858, 43784464, -5726389),
					Matrix(l, m, s, -70399, -11801406, 28649021)
				};
			}

			static inline uint32_t LightnessCube(const ufraction16_t lightness)
			{
				// Splitting the square preserves the exact shift while keeping both products in 32 bits.
				const uint32_t square = uint32_t(lightness) * lightness;
				return ((square >> 16) * lightness << 2)
					+ ((uint32_t(uint16_t(square)) * lightness) >> 14);
			}

			static inline bool InGamut(const rgb_t rgb, const uint32_t lightnessCube)
			{
				const int64_t ceiling = int64_t(1) << 55;
				return rgb.red >= GAMUT_MARGIN && rgb.green >= GAMUT_MARGIN && rgb.blue >= GAMUT_MARGIN
					&& int64_t(rgb.red + GAMUT_MARGIN) * lightnessCube <= ceiling
					&& int64_t(rgb.green + GAMUT_MARGIN) * lightnessCube <= ceiling
					&& int64_t(rgb.blue + GAMUT_MARGIN) * lightnessCube <= ceiling;
			}

			struct polynomial_t
			{
				int32_t linear;
				int32_t quadratic;
				int32_t cubic;
				int32_t constant;
			};

			static inline int32_t ScaleQ15(const int32_t value, const uint16_t ratio)
			{
				// Split a signed Q24 value into whole and fractional Q15 parts, avoiding a 64-bit product.
				const int16_t whole = int16_t(value >> 15);
				const uint16_t fraction = uint16_t(uint32_t(value) & 32767U);
				return int32_t(whole) * ratio + int32_t((uint32_t(fraction) * ratio) >> 15);
			}

			static inline int32_t Evaluate(const polynomial_t& polynomial, const uint16_t ratio)
			{
				return polynomial.constant + ScaleQ15(polynomial.linear
					+ ScaleQ15(polynomial.quadratic + ScaleQ15(polynomial.cubic, ratio), ratio), ratio);
			}

			static inline bool ChannelInGamut(const int32_t value, const int32_t upper)
			{
				const int32_t margin = GAMUT_MARGIN + 64;
				return value >= margin && value <= upper - margin;
			}

			static inline uint16_t ConstrainAtRoot(uint16_t high, const int32_t numerator, const int32_t denominator,
				const polynomial_t& channel, const int32_t upper)
			{
				if (denominator == 0) return high;
				const uint32_t n = numerator < 0 ? uint32_t(0) - uint32_t(numerator) : uint32_t(numerator);
				const uint32_t d = denominator < 0 ? uint32_t(0) - uint32_t(denominator) : uint32_t(denominator);
				uint16_t root;
				if ((numerator < 0) != (denominator < 0))
				{
					// Signed division truncates toward zero for a negative root near zero.
					if (n > ((d - 1) >> 15)) return high;
					root = 0;
				}
				else if (n >= d)
				{
					if (n - d > ((d - 1) >> 15)) return high;
					root = UFraction16::FRACTION_1X;
				}
				else
					root = UFraction16::GetScalar(n, d);
				for (int8_t offset = -2; offset <= 2; ++offset)
				{
					// Negative candidates wrap above the UQ0.15 upper bound and fail the range check.
					const uint16_t candidate = uint16_t(uint16_t(root) + uint16_t(offset));
					if (candidate > 0 && candidate < high
						&& !ChannelInGamut(Evaluate(channel, candidate), upper))
						high = candidate;
				}
				return high;
			}

			static inline uint16_t ConstrainAtExtrema(uint16_t high, const polynomial_t& channel, const int32_t upper)
			{
				// The derivative is a quadratic Bezier with these three control values.
				const int32_t first = channel.linear;
				const int32_t middle = channel.linear + channel.quadratic;
				const int32_t last = channel.linear + 2 * channel.quadratic + 3 * channel.cubic;
				if ((first >= 0 && middle >= 0 && last >= 0) || (first <= 0 && middle <= 0 && last <= 0))
					return high;
				// The Q24 RGB coefficient bounds keep a, b and both root numerators within int32_t.
				const int32_t a = 3 * channel.cubic;
				const int32_t b = 2 * channel.quadratic;
				if (a == 0) return ConstrainAtRoot(high, -channel.linear, b, channel, upper);
				const int64_t discriminant = int64_t(b) * b - int64_t(4) * a * channel.linear;
				if (discriminant < 0) return high;
				const int32_t root = int32_t(SquareRoot64(uint64_t(discriminant)));
				high = ConstrainAtRoot(high, -b - root, 2 * a, channel, upper);
				return ConstrainAtRoot(high, -b + root, 2 * a, channel, upper);
			}

			static inline ufraction16_t RelativeRatio(const uint32_t lightnessCube, const direction_t direction)
			{
				const int32_t x = direction.cosine >> 6, y = direction.sine >> 6;
				const int32_t l = Matrix(x, y, 0, 6649445, 3620586, 0);
				const int32_t m = Matrix(x, y, 0, -1771025, -1071295, 0);
				const int32_t s = Matrix(x, y, 0, -1501295, -21667532, 0);
				const int32_t ll = Multiply(l, l), mm = Multiply(m, m), ss = Multiply(s, s);
				const int32_t lll = Multiply(ll, l), mmm = Multiply(mm, m), sss = Multiply(ss, s);
				uint16_t low = 0;
				uint16_t high = UFraction16::FRACTION_1X;
				polynomial_t channels[3];
				const int32_t upper = lightnessCube <= uint32_t(UNIT)
					? INT32_MAX : int32_t(UFraction32::GetScalar<uint32_t>(uint32_t(UNIT), lightnessCube));
				// A cubic can leave and re-enter the gamut near blue. Search only the neutral-connected interval.
				for (uint8_t row = 0; row < 3; ++row)
				{
#if defined(ARDUINO_ARCH_AVR)
					const int32_t r = int32_t(pgm_read_dword(&Lut::Saturation::RgbRows[row][0]));
					const int32_t g = int32_t(pgm_read_dword(&Lut::Saturation::RgbRows[row][1]));
					const int32_t b = int32_t(pgm_read_dword(&Lut::Saturation::RgbRows[row][2]));
#else
					const int32_t r = Lut::Saturation::RgbRows[row][0], g = Lut::Saturation::RgbRows[row][1], b = Lut::Saturation::RgbRows[row][2];
#endif
					channels[row] = { 3 * Matrix(l, m, s, r, g, b),
						3 * Matrix(ll, mm, ss, r, g, b), Matrix(lll, mmm, sss, r, g, b), r + g + b };
					high = ConstrainAtExtrema(high, channels[row], upper);
				}
				// The polynomial and direct Q24 transform differ by rounding; reserve an extra 64 units.
				while (low < high)
				{
					const uint16_t middle = uint16_t(low + (uint16_t(high - low + 1U) >> 1));
					if (ChannelInGamut(Evaluate(channels[0], middle), upper)
						&& ChannelInGamut(Evaluate(channels[1], middle), upper)
						&& ChannelInGamut(Evaluate(channels[2], middle), upper))
						low = middle;
					else
						high = middle - 1;
				}
				return low;
			}

			static inline int32_t PastelDeviation(const ufraction16_t ratio)
			{
				// For every hue, |RGB/L^3 - 1| <= 6.625*t + 8.75*t^2 + 3.875*t^3.
				// These outward-rounded bounds follow from the LMS direction norms and RGB rows.
				return ScaleQ15(111149056 + ScaleQ15(146800640 + ScaleQ15(65011712, ratio), ratio), ratio);
			}

			static inline ufraction16_t PastelRatio(const uint32_t lightnessCube)
			{
				uint16_t low = 0;
				uint16_t high = 8192;
				while (low < high)
				{
					const uint16_t middle = uint16_t(low + (uint16_t(high - low + 1U) >> 1));
					const int32_t deviation = PastelDeviation(middle) + GAMUT_MARGIN;
					if (deviation <= UNIT && int64_t(UNIT + deviation) * lightnessCube <= (int64_t(1) << 55))
						low = middle;
					else
						high = middle - 1;
				}
				return low;
			}

			template<bool PASTEL, typename color_t, typename component_t, component_t COMPONENT_MAX, typename ColorFunc>
			static inline color_t ToRgb(const ufraction16_t lightness, const ufraction16_t saturation,
				const Trigonometry::angle_t hue, ColorFunc&& colorFunc)
			{
				if (lightness == 0)
					return colorFunc(component_t(0), component_t(0), component_t(0));
				if (lightness == UFraction16::FRACTION_1X)
					return colorFunc(COMPONENT_MAX, COMPONENT_MAX, COMPONENT_MAX);
				const uint32_t cube = LightnessCube(lightness);
				const component_t neutral = component_t(Fraction(ufraction16_t(cube >> 16), COMPONENT_MAX));
				if (saturation == 0 || cube == 0)
					return colorFunc(neutral, neutral, neutral);

				const direction_t direction = Direction(hue);
				const ufraction16_t maximum = PASTEL ? PastelRatio(cube) : RelativeRatio(cube, direction);
				ufraction16_t ratio = Fraction(saturation, maximum);
				if (ratio == 0)
					return colorFunc(neutral, neutral, neutral);
				rgb_t rgb = NormalizedRgb(ratio, direction);
				// Revalidate the scaled candidate, not just the searched boundary.
				while (!InGamut(rgb, cube))
				{
					--ratio;
					if (ratio == 0)
						return colorFunc(neutral, neutral, neutral);
					rgb = NormalizedRgb(ratio, direction);
				}
				const ufraction16_t red = ufraction16_t((uint64_t(rgb.red) * cube) >> 40);
				const ufraction16_t green = ufraction16_t((uint64_t(rgb.green) * cube) >> 40);
				const ufraction16_t blue = ufraction16_t((uint64_t(rgb.blue) * cube) >> 40);
				return colorFunc(component_t(Fraction(red, COMPONENT_MAX)),
					component_t(Fraction(green, COMPONENT_MAX)), component_t(Fraction(blue, COMPONENT_MAX)));
			}
		}

		/// <summary>
		/// Gamut-relative OKLCH saturation to linear RGB. Not HSLuv or Okhsl.
		/// Lightness and saturation must be UQ0.15 in [0, 32768]; hue wraps modulo 65536.
		/// Saturation one approaches the hue-specific gamut boundary from inside.
		/// </summary>
		template<typename color_t, typename component_t, component_t COMPONENT_MAX, typename ColorFunc>
		static inline color_t TemplateOklchRelative(const ufraction16_t lightness, const ufraction16_t saturation,
			const Trigonometry::angle_t hue, ColorFunc&& colorFunc)
		{
			return SaturationImplementation::ToRgb<false, color_t, component_t, COMPONENT_MAX>(
				lightness, saturation, hue, colorFunc);
		}

		/// <summary>
		/// OKLCH saturation using a conservative, hue-independent gamut bound. Not HPLuv.
		/// The bound is an inscribed pastel region, not the largest possible circle.
		/// Lightness and saturation must be UQ0.15 in [0, 32768]; hue wraps modulo 65536.
		/// </summary>
		template<typename color_t, typename component_t, component_t COMPONENT_MAX, typename ColorFunc>
		static inline color_t TemplateOklchPastel(const ufraction16_t lightness, const ufraction16_t saturation,
			const Trigonometry::angle_t hue, ColorFunc&& colorFunc)
		{
			return SaturationImplementation::ToRgb<true, color_t, component_t, COMPONENT_MAX>(
				lightness, saturation, hue, colorFunc);
		}
	}
}
#endif
