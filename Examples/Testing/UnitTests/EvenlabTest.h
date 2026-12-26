#ifndef _EVENLAB_TEST_h
#define _EVENLAB_TEST_h

#include <IntegerSignal.h>
#include <math.h>

namespace IntegerSignal
{
	namespace Color
	{
		namespace Test
		{
			namespace EvenlabTest
			{
				struct lab_t { double l, a, b; };
				struct rgb_t { double r, g, b; };

				static double Curve(const double x)
				{
					return x > 216.0 / 24389.0 ? cbrt(x) : x * (841.0 / 108.0) + 4.0 / 29.0;
				}

				static double InverseCurve(const double x)
				{
					return x > 6.0 / 29.0 ? x * x * x : (x - 4.0 / 29.0) * (108.0 / 841.0);
				}

				static lab_t Reference(const double r, const double g, const double b)
				{
					const double l = Curve(.4250511451 * r + .5237604429 * g + .0511884120 * b);
					const double y = Curve(.2126390059 * r + .7151686788 * g + .0721923154 * b);
					const double s = Curve(.0715536254 * r + .2665478040 * g + .6618985705 * b);
					const double a = 3.935 * (l - y) - .6056 * (y - s);
					const double c = .2014 * (l - y) + 1.881 * (y - s);
					const double k = 1.3 / (1 + 1.5 * sqrt(a * a + c * c));
					return { 1.16 * y - .16, a * k, c * k };
				}

				static rgb_t ReferenceRgb(const lab_t lab)
				{
					const double denominator = 1.3 - 1.5 * sqrt(lab.a * lab.a + lab.b * lab.b);
					const double k = 1.0 / (denominator > .1 ? denominator : .1);
					const double a = lab.a * k, b = lab.b * k;
					const double h = (lab.l + .16) / 1.16;
					const double y = InverseCurve(h);
					const double l = InverseCurve(h + .2500098741 * a + .0804922806 * b);
					const double s = InverseCurve(h + .0267687340 * a - .5230137452 * b);
					return { 3.7132950976 * l - 2.7231328360 * y + .0098377385 * s,
						-1.1086074284 * l + 2.2705141366 * y - .1619067083 * s,
						.0450176967 * l - .6199598375 * y + 1.5749421408 * s };
				}

				static lab_t ReferenceLch(const double l, const double chroma, const double hue)
				{
					const double denominator = 1.3 - 1.5 * chroma;
					const double open = chroma / (denominator > .1 ? denominator : .1);
					const double scale = open / (1 + open), delta = l - .5;
					const double k0 = -.0292 * scale + .0557 * delta;
					const double k1 = -.1398 * scale - .0988 * delta;
					const double k2 = -.0754 * scale - .2376 * delta;
					const double k3 = -.5594 * scale + .1603 * delta;
					const double angle = hue - k0 - k1 * cos(hue) - k2 * sin(hue) - k3 * exp(-4 - 4 * sin(hue));
					return { l, chroma * cos(angle), chroma * sin(angle) };
				}

				static double Clamp(const double value)
				{
					return value < 0 ? 0 : value > 1 ? 1 : value;
				}

				static void Record(double& maximum, const double actual, const double expected)
				{
					const double error = fabs(actual - expected);
					if (error > maximum) maximum = error;
				}

				static bool RunTests()
				{
					Serial.println(F("Starting Evenlab reference tests..."));
					double labError = 0, rgbError = 0, roundTripError = 0, hueError = 0, extremeError = 0;
					bool formatsPass = true;
					for (uint8_t ri = 0; ri <= 8; ++ri)
						for (uint8_t gi = 0; gi <= 8; ++gi)
							for (uint8_t bi = 0; bi <= 8; ++bi)
							{
								const uint16_t r = uint16_t(ri) * 4096, g = uint16_t(gi) * 4096, b = uint16_t(bi) * 4096;
								const lab_t ref = Reference(r / 32768.0, g / 32768.0, b / 32768.0);
								const Evenlab::evenlab_t actual = Evenlab::FromLinearRgb(r, g, b);
								Record(labError, actual.lightness / 32768.0, ref.l);
								Record(labError, actual.a / 16384.0, ref.a);
								Record(labError, actual.b / 16384.0, ref.b);
								const auto rgb = RgbFraction16::ColorEvenlab(actual);
								Record(roundTripError, rgb.red / 32768.0, r / 32768.0);
								Record(roundTripError, rgb.green / 32768.0, g / 32768.0);
								Record(roundTripError, rgb.blue / 32768.0, b / 32768.0);
								const rgb_t referenceRgb = ReferenceRgb({ actual.lightness / 32768.0, actual.a / 16384.0, actual.b / 16384.0 });
								Record(rgbError, rgb.red / 32768.0, Clamp(referenceRgb.r));
								Record(rgbError, rgb.green / 32768.0, Clamp(referenceRgb.g));
								Record(rgbError, rgb.blue / 32768.0, Clamp(referenceRgb.b));
								const auto lch = Evenlab::ToEvenlch(actual);
								const auto recovered = Evenlab::FromEvenlch(lch.lightness, lch.chroma, lch.hue);
								Record(hueError, recovered.a / 16384.0, actual.a / 16384.0);
								Record(hueError, recovered.b / 16384.0, actual.b / 16384.0);
							}
					for (uint8_t li = 0; li <= 4; ++li)
						for (uint8_t hi = 0; hi < 32; ++hi)
						{
							const uint16_t lightness = uint16_t(li) * 8192, chroma = 8192, hue = uint16_t(hi) * 2048;
							const lab_t ref = ReferenceLch(lightness / 32768.0, chroma / 32768.0, hue * (6.2831853071795864769 / 65536.0));
							const auto actual = Evenlab::FromEvenlch(lightness, chroma, hue);
							Record(hueError, actual.a / 16384.0, ref.a);
							Record(hueError, actual.b / 16384.0, ref.b);
						}
					const uint16_t chromas[] = { 0, 8192, 26214, 32768, 65535 };
					for (uint8_t li = 0; li <= 4; ++li)
						for (uint8_t ci = 0; ci < 5; ++ci)
							for (uint8_t hi = 0; hi < 32; ++hi)
							{
								const uint16_t l = uint16_t(li) * 8192, c = chromas[ci], h = uint16_t(hi) * 2048;
								const lab_t ref = ReferenceLch(l / 32768.0, c / 32768.0, h * (6.2831853071795864769 / 65536.0));
								const rgb_t expected = ReferenceRgb(ref);
								const auto rgb = RgbFraction16::ColorEvenlch(l, c, h);
								Record(extremeError, rgb.red / 32768.0, Clamp(expected.r));
								Record(extremeError, rgb.green / 32768.0, Clamp(expected.g));
								Record(extremeError, rgb.blue / 32768.0, Clamp(expected.b));
								const auto rgb8 = Rgb8::ColorEvenlch(l, c, h);
								const auto rgb10 = Rgb10::ColorEvenlch(l, c, h);
								formatsPass &= Rgb8::Red(rgb8) == FixedPoint::ScalarFraction::Fraction(rgb.red, uint8_t(255));
								formatsPass &= Rgb8::Green(rgb8) == FixedPoint::ScalarFraction::Fraction(rgb.green, uint8_t(255));
								formatsPass &= Rgb8::Blue(rgb8) == FixedPoint::ScalarFraction::Fraction(rgb.blue, uint8_t(255));
								formatsPass &= Rgb10::Red(rgb10) == FixedPoint::ScalarFraction::Fraction(rgb.red, uint16_t(1023));
								formatsPass &= Rgb10::Green(rgb10) == FixedPoint::ScalarFraction::Fraction(rgb.green, uint16_t(1023));
								formatsPass &= Rgb10::Blue(rgb10) == FixedPoint::ScalarFraction::Fraction(rgb.blue, uint16_t(1023));
							}
					Serial.print(F("Evenlab max error lab/rgb/round-trip/hue/extreme: "));
					Serial.print(labError, 6); Serial.print('/'); Serial.print(rgbError, 6); Serial.print('/');
					Serial.print(roundTripError, 6); Serial.print('/'); Serial.print(hueError, 6); Serial.print('/'); Serial.println(extremeError, 6);
					Serial.println(formatsPass ? F("Evenlab RGB formats PASSED.") : F("Evenlab RGB formats FAILED."));
					const bool pass = formatsPass && labError <= .002 && rgbError <= .003 && roundTripError <= .005 && hueError <= .003 && extremeError <= .01;
					Serial.println(pass ? F("Evenlab tests PASSED.") : F("Evenlab tests FAILED."));
					return pass;
				}
			}
		}
	}
}
#endif
