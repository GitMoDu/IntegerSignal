#ifndef _INTEGER_SIGNAL_COLOR_EVENLAB_h
#define _INTEGER_SIGNAL_COLOR_EVENLAB_h

// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The Evenlab authors
// Adapted from Evenlab 0.1: https://meetevenlab.vercel.app/evenlab.glsl.txt
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "../Base/Operation.h"
#include "../Base/SquareRoot.h"
#include "../FixedPoint/ScalarFraction.h"
#include "../Trigonometry/Trigonometry.h"
#include "Lut/OklchCordicLut.h"
#include "Lut/OklchSaturationLut.h"

namespace IntegerSignal
{
	/// Evenlab 0.1 and corrected Evenlch. RGB arguments are linear-light, not sRGB encoded.
	/// RGB and lightness inputs above UQ0.15 one are clamped; RGB outputs are clamped to gamut.
	/// Conversions use fixed-point approximations and may be slow on small microcontrollers.
	namespace Evenlab
	{
		using namespace FixedPoint::ScalarFraction;

		/// Lightness UQ0.15 [0,1], where 0/1 are black/white. a/b are signed Q0.14 [-1,1];
		/// a=b=0 is achromatic, and a/b values outside the public range are clamped.
		struct evenlab_t { ufraction16_t lightness; fraction16_t a; fraction16_t b; };

		/// Lightness/chroma UQ0.15. Lightness [0,1], chroma [0,65535/32768=2); hue is modular angle_t.
		/// Chroma 0 is achromatic and hue is ignored. FromEvenlch clips Cartesian a/b to [-1,1];
		/// direct EvenlchToRgb keeps full chroma and clamps out-of-gamut RGB components.
		struct evenlch_t { ufraction16_t lightness; ufraction16_t chroma; Trigonometry::angle_t hue; };

		namespace Implementation
		{
			static constexpr int32_t Q15 = 32768;
			static constexpr int32_t Q24 = 16777216;
			static constexpr int32_t HALF_Q24 = 8388608;
			static constexpr int32_t TWO_PI_Q24 = 105414357;

			static inline int32_t MulQ24(const int32_t a, const int32_t b)
			{
				return int32_t((int64_t(a) * b) >> 24);
			}

			static inline int32_t LimitQ14(const int32_t value)
			{
				return LimitValue<int32_t>(value, -16384, 16384);
			}

			static inline int32_t MatrixQ24(const int32_t x, const int32_t y, const int32_t z,
				const int32_t cx, const int32_t cy, const int32_t cz)
			{
				return MulQ24(x, cx) + MulQ24(y, cy) + MulQ24(z, cz);
			}

			static inline int32_t CubeRootQ24(int32_t cone)
			{
				if (cone <= 0) return 0;
				int32_t x = cone > Q24 ? cone : Q24;
				for (uint8_t i = 0; i < 12; ++i)
				{
					const int64_t first = (int64_t(cone) << 24) / x;
					const int64_t second = (first << 24) / x;
					const int32_t next = int32_t((int64_t(2) * x + second) / 3);
					if (next == x) break;
					x = next;
				}
				return x;
			}

			static inline int32_t ExpQ24(int32_t x)
			{
				// The hue exponent is in [-8,0]. Range reduction avoids large Taylor terms.
				x /= 16;
				int32_t sum = Q24, term = Q24;
				for (int32_t n = 1; n <= 12; ++n)
				{
					term = MulQ24(term, x) / n;
					sum += term;
					if (term == 0) break;
				}
				for (uint8_t i = 0; i < 4; ++i) sum = MulQ24(sum, sum);
				return sum;
			}

			static inline int32_t LengthQ24(const int32_t a, const int32_t b)
			{
				return int32_t(SquareRoot64(uint64_t(int64_t(a) * a) + uint64_t(int64_t(b) * b)));
			}

			static inline int32_t HueToRadians(const Trigonometry::angle_t hue)
			{
				return int32_t((int64_t(hue) * TWO_PI_Q24) >> 16);
			}

			static inline Trigonometry::angle_t RadiansToHue(int32_t radians)
			{
				while (radians < 0) radians += TWO_PI_Q24;
				while (radians >= TWO_PI_Q24) radians -= TWO_PI_Q24;
				return Trigonometry::angle_t((int64_t(radians) * 65536) / TWO_PI_Q24);
			}

			struct direction_t { int32_t cosine; int32_t sine; };

			static inline direction_t DirectionQ24(int32_t radians)
			{
				while (radians < 0) radians += TWO_PI_Q24;
				while (radians >= TWO_PI_Q24) radians -= TWO_PI_Q24;
				const uint32_t turn = uint32_t((int64_t(radians) * (int64_t(1) << 32)) / TWO_PI_Q24);
				int32_t angle = int32_t(turn & 0x3fffffffUL);
				int32_t x = 652032874, y = 0;
				for (uint8_t i = 0; i < Oklch::Lut::Saturation::DirectionStepCount; ++i)
				{
#if defined(ARDUINO_ARCH_AVR)
					const int32_t step = int32_t(pgm_read_dword(&Oklch::Lut::Saturation::DirectionSteps[i]));
#else
					const int32_t step = Oklch::Lut::Saturation::DirectionSteps[i];
#endif
					const int32_t previousX = x;
					if (angle >= 0) { x -= y >> i; y += previousX >> i; angle -= step; }
					else { x += y >> i; y -= previousX >> i; angle += step; }
				}
				const int32_t c = x >> 6, s = y >> 6;
				switch (turn >> 30)
				{
				case 0: return { c, s };
				case 1: return { -s, c };
				case 2: return { -c, -s };
				default: return { s, -c };
				}
			}

			static inline Trigonometry::angle_t CordicAngle(const int32_t a, const int32_t b)
			{
				if (a == 0 && b == 0) return 0;
				int32_t x = a, y = b, angle = 0;
				if (x < 0) { x = -x; y = -y; angle = 32768; }
				for (uint8_t i = 0; i < Oklch::Lut::Cordic::AngleStepCount; ++i)
				{
					const int32_t previousX = x;
					const int16_t step = int16_t(Oklch::Lut::Cordic::AngleStep(i));
					if (y > 0) { x += y >> i; y -= previousX >> i; angle += step; }
					else if (y < 0) { x -= y >> i; y += previousX >> i; angle -= step; }
				}
				return Trigonometry::angle_t(uint16_t(angle));
			}

			static inline int32_t OpenDenominator(const int32_t chroma)
			{
				const int32_t denominator = 21810381 - int32_t((int64_t(3) * chroma) / 2);
				return denominator < 1677722 ? 1677722 : denominator;
			}

			static inline int32_t HueChromaScale(const int32_t chroma)
			{
				// c*open/(1+c*open) = c/(denominator+c); no widened chroma product.
				return int32_t((int64_t(chroma) * Q24) / (int64_t(OpenDenominator(chroma)) + chroma));
			}

			static inline int32_t Curve(const int32_t cone, const int32_t threshold,
				const int32_t factor, const int32_t slope)
			{
				const int32_t above = cone > threshold ? cone : threshold;
				return MulQ24(CubeRootQ24(above), factor) + MulQ24(slope, cone - above);
			}

			static inline evenlab_t FromLinearRgb(const ufraction16_t red,
				const ufraction16_t green, const ufraction16_t blue)
			{
				const int32_t rq = LimitValue<int32_t>(red, 0, Q15) * 512;
				const int32_t gq = LimitValue<int32_t>(green, 0, Q15) * 512;
				const int32_t bq = LimitValue<int32_t>(blue, 0, Q15) * 512;
				if (rq == Q24 && gq == Q24 && bq == Q24) return { Q15, 0, 0 };
				const int32_t cx = MatrixQ24(rq, gq, bq, 16777216, 20673376, 2020460);
				const int32_t cy = MatrixQ24(rq, gq, bq, 16777216, 56426803, 5695973);
				const int32_t cz = MatrixQ24(rq, gq, bq, 16777216, 62497603, 155195704);
				const int32_t fx = Curve(cx, 349573, 49637705, 218513394);
				const int32_t fy = Curve(cy, 698774, 11616060, 32225010);
				const int32_t fz = Curve(cz, 2076577, 4218095, 5661215);
				const int32_t ab = MatrixQ24(fx, fy, fz, Q24, -65671230, Q24);
				const int32_t bb = MatrixQ24(fx, fy, fz, 858686, 24292252, -52110210);
				const int32_t c = LengthQ24(ab, bb);
				int32_t denominator = Q24 + (3 * c / 2);
				const int32_t sa = int32_t((int64_t(ab) * 21810381) / denominator);
				const int32_t sb = int32_t((int64_t(bb) * 21810381) / denominator);
				const int32_t l15 = (fy - 2684355) >> 9;
				if (rq == gq && gq == bq)
					return { ufraction16_t(LimitValue<int32_t>(l15, 0, Q15)), 0, 0 };
				return { ufraction16_t(LimitValue<int32_t>(l15, 0, Q15)),
					fraction16_t(LimitQ14(sa >> 10)), fraction16_t(LimitQ14(sb >> 10)) };
			}

			struct cartesian_q24_t { int32_t a; int32_t b; };

			static inline cartesian_q24_t EvenlchToCartesian(const ufraction16_t lightness,
				const ufraction16_t chroma, const Trigonometry::angle_t hue)
			{
				const ufraction16_t boundedLightness = ufraction16_t(LimitValue<int32_t>(lightness, 0, Q15));
				if (chroma == 0) return { 0, 0 };
				const int32_t lq = int32_t(boundedLightness) * 512;
				const int32_t cq = int32_t(chroma) * 512;
				const int32_t hr = HueToRadians(hue);
				const direction_t direction = DirectionQ24(hr);
				const int32_t c0 = direction.cosine, s0 = direction.sine;
				const int32_t scale = HueChromaScale(cq);
				const int32_t delta = lq - HALF_Q24;
				const int32_t k0 = MulQ24(scale, -489895) + MulQ24(delta, 934491);
				const int32_t k1 = MulQ24(scale, -2345455) + MulQ24(delta, -1657589);
				const int32_t k2 = MulQ24(scale, -1265002) + MulQ24(delta, -3986267);
				const int32_t k3 = MulQ24(scale, -9385175) + MulQ24(delta, 2689388);
				const int32_t exponent = -4 * Q24 - MulQ24(4 * Q24, s0);
				const int32_t blue = MulQ24(k3, ExpQ24(exponent));
				const int32_t corrected = hr - (k0 + MulQ24(k1, c0) + MulQ24(k2, s0) + blue);
				const direction_t abDirection = DirectionQ24(corrected);
				return { MulQ24(cq, abDirection.cosine), MulQ24(cq, abDirection.sine) };
			}

			static inline evenlab_t EvenlchToLab(const ufraction16_t lightness,
				const ufraction16_t chroma, const Trigonometry::angle_t hue)
			{
				const cartesian_q24_t ab = EvenlchToCartesian(lightness, chroma, hue);
				return { ufraction16_t(LimitValue<int32_t>(lightness, 0, Q15)),
					fraction16_t(LimitQ14(ab.a >> 10)), fraction16_t(LimitQ14(ab.b >> 10)) };
			}

			static inline evenlch_t LabToEvenlch(const evenlab_t lab)
			{
				const ufraction16_t lightness = ufraction16_t(LimitValue<int32_t>(lab.lightness, 0, Q15));
				const int32_t lq = int32_t(lightness) * 512;
				const int32_t aq = LimitQ14(lab.a) * 1024;
				const int32_t bq = LimitQ14(lab.b) * 1024;
				const int32_t cq = LengthQ24(aq, bq);
				if (cq == 0) return { lightness, 0, 0 };
				const int32_t angle = HueToRadians(CordicAngle(aq, bq));
				int32_t hue = angle;
				const int32_t scale = HueChromaScale(cq);
				const int32_t delta = lq - HALF_Q24;
				const int32_t k0 = MulQ24(scale, -489895) + MulQ24(delta, 934491);
				const int32_t k1 = MulQ24(scale, -2345455) + MulQ24(delta, -1657589);
				const int32_t k2 = MulQ24(scale, -1265002) + MulQ24(delta, -3986267);
				const int32_t k3 = MulQ24(scale, -9385175) + MulQ24(delta, 2689388);
				for (uint8_t i = 0; i < 4; ++i)
				{
					const direction_t direction = DirectionQ24(hue);
					const int32_t c = direction.cosine, s = direction.sine;
					const int32_t exponent = -4 * Q24 - MulQ24(4 * Q24, s);
					const int32_t blue = MulQ24(k3, ExpQ24(exponent));
					const int32_t residual = hue - (k0 + MulQ24(k1, c) + MulQ24(k2, s) + blue) - angle;
					const int32_t derivative = Q24 + MulQ24(k1, s) - MulQ24(k2, c)
						+ MulQ24(MulQ24(4 * Q24, c), blue);
					if (derivative == 0) break;
					const int32_t step = int32_t((int64_t(residual) * Q24) / derivative);
					hue -= step;
				}
				return { lightness, ufraction16_t(LimitValue<int32_t>(cq >> 9, 0, 65535)), RadiansToHue(hue) };
			}

			template<typename component_t, uint32_t COMPONENT_MAX>
			static inline evenlab_t FromNativeRgb(const component_t red,
				const component_t green, const component_t blue)
			{
				static_assert(COMPONENT_MAX > 0 && uint32_t(component_t(COMPONENT_MAX)) == COMPONENT_MAX,
					"COMPONENT_MAX must be nonzero and representable by component_t");
				const ufraction16_t rq = UFraction16::GetScalar<component_t>(red > COMPONENT_MAX ? component_t(COMPONENT_MAX) : red, component_t(COMPONENT_MAX));
				const ufraction16_t gq = UFraction16::GetScalar<component_t>(green > COMPONENT_MAX ? component_t(COMPONENT_MAX) : green, component_t(COMPONENT_MAX));
				const ufraction16_t bq = UFraction16::GetScalar<component_t>(blue > COMPONENT_MAX ? component_t(COMPONENT_MAX) : blue, component_t(COMPONENT_MAX));
				return FromLinearRgb(rq, gq, bq);
			}

			struct rgb_q15_t { ufraction16_t red; ufraction16_t green; ufraction16_t blue; };

#if defined(__AVR__)
			// Share the expensive inverse math across RGB formats on flash-limited AVR.
			__attribute__((noinline))
#endif
				static inline rgb_q15_t CartesianToLinearRgb(const ufraction16_t lightness,
					const int32_t aq, const int32_t bq)
			{
				const int32_t lq = LimitValue<int32_t>(lightness, 0, Q15) * 512;
				if (lq == Q24 && aq == 0 && bq == 0)
					return { Q15, Q15, Q15 };
				const int32_t chroma = LengthQ24(aq, bq);
				const int32_t open = int32_t((int64_t(Q24) << 24) / OpenDenominator(chroma));
				const int32_t sa = MulQ24(aq, open), sb = MulQ24(bq, open);
				const int32_t y = MulQ24(lq, 40359709) + 6457553;
				const int32_t rRoot = y + MulQ24(sa, 11704778) + MulQ24(sb, 3768428);
				const int32_t gRoot = y;
				const int32_t bRoot = y + MulQ24(sa, 1253239) - MulQ24(sb, 24486072);
				const auto unroot = [](const int32_t root) -> int64_t
					{
						const int64_t above = root > 9686330 ? root : 9686330;
						// Q20 range reduction bounds the cubic product even for chroma near 2.
						if (above > int64_t(16) * Q24)
						{
							const int64_t reduced = above >> 4;
							const int64_t square = (reduced * reduced) >> 20;
							return (((square * reduced) >> 20) * 16) - above + root;
						}
						const int64_t square = (above * above) >> 24;
						return ((square * above) >> 24) - above + root;
					};
				// The bounded Q24 roots, cubes and matrix products fit in int64_t.
				const int64_t rr = unroot(rRoot), gr = unroot(gRoot), br = unroot(bRoot);
				const int64_t red = (rr * 2866956 - gr * 2102473 + br * 7596) >> 24;
				const int64_t green = (-rr * 855932 + gr * 1753015 - br * 125005) >> 24;
				const int64_t blue = (rr * 34757 - gr * 478658 + br * 1215979) >> 24;
				return { ufraction16_t(LimitValue<int64_t>(red >> 9, 0, Q15)),
					ufraction16_t(LimitValue<int64_t>(green >> 9, 0, Q15)),
					ufraction16_t(LimitValue<int64_t>(blue >> 9, 0, Q15)) };
			}

			template<typename color_t, typename component_t, component_t COMPONENT_MAX, typename ColorFunc>
			static inline color_t CartesianToRgb(const ufraction16_t lightness,
				const int32_t aq, const int32_t bq, ColorFunc&& colorFunc)
			{
				const rgb_q15_t rgb = CartesianToLinearRgb(lightness, aq, bq);
				return colorFunc(component_t(Fraction(rgb.red, COMPONENT_MAX)),
					component_t(Fraction(rgb.green, COMPONENT_MAX)), component_t(Fraction(rgb.blue, COMPONENT_MAX)));
			}
		}

		static inline evenlab_t FromLinearRgb(const ufraction16_t red,
			const ufraction16_t green, const ufraction16_t blue)
		{
			return Implementation::FromLinearRgb(red, green, blue);
		}

		/// Native unsigned RGB components are clamped to COMPONENT_MAX, which must be nonzero
		/// and representable by rgb_component_t. No sRGB transfer curve is applied.
		template<typename rgb_component_t, uint32_t COMPONENT_MAX>
		static inline evenlab_t FromRgb(const rgb_component_t red,
			const rgb_component_t green, const rgb_component_t blue)
		{
			return Implementation::FromNativeRgb<rgb_component_t, COMPONENT_MAX>(red, green, blue);
		}

		/// Corrected perceptual hue, not the raw Cartesian angle; exact neutrals return hue zero.
		static inline evenlch_t ToEvenlch(const evenlab_t lab)
		{
			return Implementation::LabToEvenlch(lab);
		}

		/// For chroma greater than one, a or b may be clipped to the Cartesian storage range.
		static inline evenlab_t FromEvenlch(const ufraction16_t lightness,
			const ufraction16_t chroma, const Trigonometry::angle_t hue)
		{
			return Implementation::EvenlchToLab(lightness, chroma, hue);
		}

		template<typename color_t, typename component_t, component_t COMPONENT_MAX, typename ColorFunc>
		static inline color_t ToRgb(const evenlab_t lab, ColorFunc&& colorFunc)
		{
			return Implementation::CartesianToRgb<color_t, component_t, COMPONENT_MAX>(lab.lightness,
				Implementation::LimitQ14(lab.a) * 1024, Implementation::LimitQ14(lab.b) * 1024, colorFunc);
		}

		template<typename color_t, typename component_t, component_t COMPONENT_MAX, typename ColorFunc>
		static inline color_t EvenlchToRgb(const ufraction16_t lightness,
			const ufraction16_t chroma, const Trigonometry::angle_t hue, ColorFunc&& colorFunc)
		{
			const Implementation::cartesian_q24_t ab = Implementation::EvenlchToCartesian(lightness, chroma, hue);
			return Implementation::CartesianToRgb<color_t, component_t, COMPONENT_MAX>(lightness, ab.a, ab.b, colorFunc);
		}
	}
}
#endif
