#ifndef _EVENLAB_UNIT_TEST_h
#define _EVENLAB_UNIT_TEST_h

#include <IntegerSignal.h>

namespace IntegerSignal
{
	namespace Color
	{
		namespace Test
		{
			namespace EvenlabUnitTest
			{
				using namespace FixedPoint::ScalarFraction;

				static bool ExpectNear(const int32_t actual, const int32_t expected, const int32_t tolerance,
					const __FlashStringHelper* name, const uint16_t index)
				{
					const int32_t difference = actual > expected ? actual - expected : expected - actual;
					if (difference <= tolerance) return true;
					Serial.print(name); Serial.print(F(" case=")); Serial.print(index);
					Serial.print(F(" expected=")); Serial.print(expected);
					Serial.print(F(" actual=")); Serial.println(actual);
					return false;
				}

				static bool TestReferenceVectors()
				{
					struct from_rgb_t { uint16_t r, g, b, l; int16_t a, opponentB; };
					// Independently calculated from the Evenlab 0.1 reference, rounded to Q15/Q14.
					const from_rgb_t forward[] = {
						{ 0, 0, 0, 0, 0, 0 }, { 32768, 32768, 32768, 32768, 0, 0 },
						{ 32768, 0, 0, 17445, 5501, 4105 }, { 0, 32768, 0, 28749, -5282, 4805 },
						{ 0, 0, 32768, 10584, 907, -7991 }, { 32768, 32768, 0, 31830, -1642, 6165 },
						{ 4096, 16384, 24576, 23631, -2257, -3128 }, { 100, 200, 300, 1680, -229, -683 },
						{ 290, 290, 290, 2620, 0, 0 }, { 291, 291, 291, 2629, 0, 0 },
						{ 292, 292, 292, 2638, 0, 0 }
					};
					bool pass = true;
					for (uint8_t i = 0; i < sizeof(forward) / sizeof(forward[0]); ++i)
					{
						const auto& test = forward[i];
						const auto actual = Evenlab::FromLinearRgb(test.r, test.g, test.b);
						pass &= ExpectNear(actual.lightness, test.l, 20, F("RGB to Evenlab L"), i);
						pass &= ExpectNear(actual.a, test.a, 20, F("RGB to Evenlab a"), i);
						pass &= ExpectNear(actual.b, test.opponentB, 20, F("RGB to Evenlab b"), i);
					}
					struct to_rgb_t { uint16_t l; int16_t a, b; uint16_t r, g, blue; };
					const to_rgb_t reverse[] = {
						{ 0, 0, 0, 0, 0, 0 }, { 32768, 0, 0, 32768, 32768, 32768 },
						{ 16384, 0, 0, 6035, 6035, 6035 }, { 16384, 2000, -1000, 8924, 5001, 7773 },
						{ 16384, 8192, -8192, 32768, 0, 32768 },
						{ 22938, -4096, 4096, 3032, 17629, 1399 }, { 1000, 300, 100, 173, 94, 97 }
					};
					for (uint8_t i = 0; i < sizeof(reverse) / sizeof(reverse[0]); ++i)
					{
						const auto& test = reverse[i];
						const Evenlab::evenlab_t lab = { test.l, test.a, test.b };
						const auto rgb = RgbFraction16::ColorEvenlab(lab);
						pass &= ExpectNear(rgb.red, test.r, 30, F("Evenlab to RGB red"), i);
						pass &= ExpectNear(rgb.green, test.g, 30, F("Evenlab to RGB green"), i);
						pass &= ExpectNear(rgb.blue, test.blue, 30, F("Evenlab to RGB blue"), i);
					}
					struct polar_rgb_t { uint16_t l, c, h, r, g, b; };
					const polar_rgb_t polar[] = {
						{ 22938, 6554, 0, 24211, 10100, 13603 },
						{ 22938, 6554, 65535, 24210, 10100, 13604 },
						{ 8192, 40000, 18432, 25292, 0, 0 },
						{ 16384, 65535, 0, 32768, 0, 32768 },
						{ 16384, 65535, 16384, 32768, 0, 0 },
						{ 16384, 65535, 32768, 0, 32768, 0 },
						{ 16384, 65535, 49152, 32768, 0, 32768 }
					};
					for (uint8_t i = 0; i < sizeof(polar) / sizeof(polar[0]); ++i)
					{
						const auto& test = polar[i];
						const auto rgb = RgbFraction16::ColorEvenlch(test.l, test.c, test.h);
						pass &= ExpectNear(rgb.red, test.r, 30, F("Evenlch to RGB red"), i);
						pass &= ExpectNear(rgb.green, test.g, 30, F("Evenlch to RGB green"), i);
						pass &= ExpectNear(rgb.blue, test.b, 30, F("Evenlch to RGB blue"), i);
					}
					return pass;
				}

				static bool TestHueAndBounds()
				{
					struct hue_case_t { uint16_t l, c, h; int16_t a, b; };
					const hue_case_t cases[] = {
						{ 16384, 8192, 0, 4093, 156 }, { 16384, 8192, 16384, -91, 4095 },
						{ 16384, 8192, 32768, -4095, 87 }, { 16384, 8192, 49152, 446, -4072 },
						{ 22938, 6554, 65535, 3275, 124 }, { 1000, 1000, 8000, 387, 317 }
					};
					bool pass = true;
					for (uint8_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
					{
						const auto& test = cases[i];
						const auto lab = Evenlab::FromEvenlch(test.l, test.c, test.h);
						pass &= ExpectNear(lab.lightness, test.l, 0, F("Evenlch lightness"), i);
						pass &= ExpectNear(lab.a, test.a, 8, F("Evenlch corrected a"), i);
						pass &= ExpectNear(lab.b, test.b, 8, F("Evenlch corrected b"), i);
						const auto recovered = Evenlab::ToEvenlch(lab);
						const uint16_t hueDelta = uint16_t(recovered.hue - test.h);
						const uint16_t hueError = hueDelta > 32768 ? uint16_t(0 - hueDelta) : hueDelta;
						pass &= ExpectNear(recovered.chroma, test.c, 12, F("Evenlch chroma round trip"), i);
						pass &= ExpectNear(hueError, 0, 80, F("Evenlch hue round trip"), i);
					}
					const Evenlab::evenlab_t neutral = { 16384, 0, 0 };
					const auto neutralLch = Evenlab::ToEvenlch(neutral);
					pass &= ExpectNear(neutralLch.chroma, 0, 0, F("Neutral chroma"), 0);
					pass &= ExpectNear(neutralLch.hue, 0, 0, F("Neutral hue"), 0);
					const auto zeroHue = RgbFraction16::ColorEvenlch(16384, 0, 0);
					const auto otherHue = RgbFraction16::ColorEvenlch(16384, 0, 49152);
					pass &= ExpectNear(otherHue.red, zeroHue.red, 0, F("Zero chroma ignores hue red"), 0);
					pass &= ExpectNear(otherHue.green, zeroHue.green, 0, F("Zero chroma ignores hue green"), 0);
					pass &= ExpectNear(otherHue.blue, zeroHue.blue, 0, F("Zero chroma ignores hue blue"), 0);
					const auto clampedInput = Evenlab::FromLinearRgb(65535, 32768, 0);
					const auto boundedInput = Evenlab::FromLinearRgb(32768, 32768, 0);
					pass &= ExpectNear(clampedInput.lightness, boundedInput.lightness, 0, F("RGB input clamp L"), 0);
					pass &= ExpectNear(clampedInput.a, boundedInput.a, 0, F("RGB input clamp a"), 0);
					pass &= ExpectNear(clampedInput.b, boundedInput.b, 0, F("RGB input clamp b"), 0);
					const Evenlab::evenlab_t outside = { 65535, 32767, -32768 };
					const Evenlab::evenlab_t bounded = { 32768, 16384, -16384 };
					const auto outsideRgb = RgbFraction16::ColorEvenlab(outside);
					const auto boundedRgb = RgbFraction16::ColorEvenlab(bounded);
					pass &= ExpectNear(outsideRgb.red, boundedRgb.red, 0, F("Evenlab clamp red"), 0);
					pass &= ExpectNear(outsideRgb.green, boundedRgb.green, 0, F("Evenlab clamp green"), 0);
					pass &= ExpectNear(outsideRgb.blue, boundedRgb.blue, 0, F("Evenlab clamp blue"), 0);
					return pass;
				}

				static bool TestFormats()
				{
					bool pass = true;
					const Evenlab::evenlab_t white = { 32768, 0, 0 };
					pass &= ExpectNear(Rgb8::ColorEvenlab(white) == Rgb8::Color(255, 255, 255), 1, 0, F("RGB8 Evenlab white"), 0);
					pass &= ExpectNear(Rgb10::ColorEvenlab(white) == Rgb10::Color(1023, 1023, 1023), 1, 0, F("RGB10 Evenlab white"), 0);
					pass &= ExpectNear(Rgb8::ColorEvenlch(32768, 0, 65535) == Rgb8::Color(255, 255, 255), 1, 0, F("RGB8 Evenlch white"), 0);
					pass &= ExpectNear(Rgb10::ColorEvenlch(32768, 0, 65535) == Rgb10::Color(1023, 1023, 1023), 1, 0, F("RGB10 Evenlch white"), 0);
					const auto fractionWhite = RgbFraction16::ColorEvenlch(32768, 0, 65535);
					pass &= ExpectNear(fractionWhite.red, 32768, 0, F("Fractional Evenlch white red"), 0);
					pass &= ExpectNear(fractionWhite.green, 32768, 0, F("Fractional Evenlch white green"), 0);
					pass &= ExpectNear(fractionWhite.blue, 32768, 0, F("Fractional Evenlch white blue"), 0);
					for (uint16_t i = 0; i < 16; ++i)
					{
						const uint8_t r8 = uint8_t(i * 17), g8 = uint8_t(i * 73), b8 = uint8_t(i * 151);
						const uint16_t r10 = (i * 61) & 1023, g10 = (i * 127) & 1023, b10 = (i * 251) & 1023;
						const auto lab8 = Rgb8::ToEvenlab(Rgb8::Color(0, r8, g8, b8));
						const auto lab10 = Rgb10::ToEvenlab(Rgb10::Color(0, r10, g10, b10));
						const auto fraction8 = RgbFraction16::ToEvenlab(RgbFraction16::Color(
							UFraction16::GetScalar<uint8_t>(r8, 255), UFraction16::GetScalar<uint8_t>(g8, 255), UFraction16::GetScalar<uint8_t>(b8, 255)));
						const auto fraction10 = RgbFraction16::ToEvenlab(RgbFraction16::Color(
							UFraction16::GetScalar<uint16_t>(r10, 1023), UFraction16::GetScalar<uint16_t>(g10, 1023), UFraction16::GetScalar<uint16_t>(b10, 1023)));
						pass &= ExpectNear(lab8.lightness, fraction8.lightness, 0, F("RGB8 to Evenlab L"), i);
						pass &= ExpectNear(lab8.a, fraction8.a, 0, F("RGB8 to Evenlab a"), i);
						pass &= ExpectNear(lab8.b, fraction8.b, 0, F("RGB8 to Evenlab b"), i);
						pass &= ExpectNear(lab10.lightness, fraction10.lightness, 0, F("RGB10 to Evenlab L"), i);
						pass &= ExpectNear(lab10.a, fraction10.a, 0, F("RGB10 to Evenlab a"), i);
						pass &= ExpectNear(lab10.b, fraction10.b, 0, F("RGB10 to Evenlab b"), i);
						const auto lch8 = Rgb8::ToEvenlch(Rgb8::Color(0, r8, g8, b8));
						const auto lch10 = Rgb10::ToEvenlch(Rgb10::Color(0, r10, g10, b10));
						const auto expected8 = Evenlab::ToEvenlch(lab8), expected10 = Evenlab::ToEvenlch(lab10);
						const auto fractionalLch = RgbFraction16::ToEvenlch(RgbFraction16::Color(
							UFraction16::GetScalar<uint8_t>(r8, 255), UFraction16::GetScalar<uint8_t>(g8, 255), UFraction16::GetScalar<uint8_t>(b8, 255)));
						pass &= ExpectNear(fractionalLch.lightness, expected8.lightness, 0, F("Fractional to Evenlch L"), i);
						pass &= ExpectNear(fractionalLch.chroma, expected8.chroma, 0, F("Fractional to Evenlch chroma"), i);
						pass &= ExpectNear(fractionalLch.hue, expected8.hue, 0, F("Fractional to Evenlch hue"), i);
						pass &= ExpectNear(lch8.lightness, expected8.lightness, 0, F("RGB8 to Evenlch L"), i);
						pass &= ExpectNear(lch8.chroma, expected8.chroma, 0, F("RGB8 to Evenlch chroma"), i);
						pass &= ExpectNear(lch8.hue, expected8.hue, 0, F("RGB8 to Evenlch hue"), i);
						pass &= ExpectNear(lch10.lightness, expected10.lightness, 0, F("RGB10 to Evenlch L"), i);
						pass &= ExpectNear(lch10.chroma, expected10.chroma, 0, F("RGB10 to Evenlch chroma"), i);
						pass &= ExpectNear(lch10.hue, expected10.hue, 0, F("RGB10 to Evenlch hue"), i);
						const uint16_t l = i * 2048, c = i * 1000, h = i * 4096;
						const Evenlab::evenlab_t lab = { l, int16_t(int32_t(i) * 500 - 4000), int16_t(3000 - int32_t(i) * 400) };
						for (uint8_t polar = 0; polar < 2; ++polar)
						{
							const auto rgb = polar ? RgbFraction16::ColorEvenlch(l, c, h) : RgbFraction16::ColorEvenlab(lab);
							const auto rgb8 = polar ? Rgb8::ColorEvenlch(l, c, h) : Rgb8::ColorEvenlab(lab);
							const auto rgb10 = polar ? Rgb10::ColorEvenlch(l, c, h) : Rgb10::ColorEvenlab(lab);
							pass &= ExpectNear(Rgb8::Alpha(rgb8), 255, 0, F("RGB8 opaque"), i);
							pass &= ExpectNear(Rgb10::Alpha(rgb10), 3, 0, F("RGB10 opaque"), i);
							pass &= ExpectNear(Rgb8::Red(rgb8), Fraction(rgb.red, uint8_t(255)), 0, F("RGB8 output red"), i);
							pass &= ExpectNear(Rgb8::Green(rgb8), Fraction(rgb.green, uint8_t(255)), 0, F("RGB8 output green"), i);
							pass &= ExpectNear(Rgb8::Blue(rgb8), Fraction(rgb.blue, uint8_t(255)), 0, F("RGB8 output blue"), i);
							pass &= ExpectNear(Rgb10::Red(rgb10), Fraction(rgb.red, uint16_t(1023)), 0, F("RGB10 output red"), i);
							pass &= ExpectNear(Rgb10::Green(rgb10), Fraction(rgb.green, uint16_t(1023)), 0, F("RGB10 output green"), i);
							pass &= ExpectNear(Rgb10::Blue(rgb10), Fraction(rgb.blue, uint16_t(1023)), 0, F("RGB10 output blue"), i);
						}
					}
					return pass;
				}

				static bool RunTests()
				{
					Serial.println(F("Starting Evenlab and Evenlch tests..."));
					bool pass = true;
					pass &= TestReferenceVectors();
					pass &= TestHueAndBounds();
					pass &= TestFormats();
					Serial.println(pass ? F("Evenlab and Evenlch tests PASSED.") : F("Evenlab and Evenlch tests FAILED."));
					return pass;
				}
			}
		}
	}
}
#endif
