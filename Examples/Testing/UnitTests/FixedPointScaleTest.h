#ifndef _FIXED_POINT_SCALE_TEST_h
#define _FIXED_POINT_SCALE_TEST_h

#include <IntegerSignalTesting.h>

namespace IntegerSignal
{
	namespace FixedPoint
	{
		namespace FactorScale
		{
			namespace Test
			{
				static_assert(Factor::Constexpr::GetFactorU8<uint8_t>(1, 2) == UFactorScale8::SCALE_1X / 2,
					"GetFactorU8 must preserve unsigned scale semantics.");
				static_assert(Factor::Constexpr::GetFactorU16<uint16_t>(1, 2) == UFactorScale16::SCALE_1X / 2,
					"GetFactorU16 must preserve unsigned scale semantics.");
				static_assert(Factor::Constexpr::GetFactorU32<uint32_t>(1, 2) == UFactorScale32::SCALE_1X / 2,
					"GetFactorU32 must preserve unsigned scale semantics.");
				static_assert(Factor::GetFactorS8<int32_t>(-1, 2) == -8,
					"Automatic GetFactorS8 must be constexpr-capable.");
				static_assert(Factor::GetFactorS16<int32_t>(-1, 2) == -128,
					"Automatic GetFactorS16 must be constexpr-capable.");
				static_assert(Factor::GetFactorS32<int32_t>(-1, 2) == -32768,
					"Automatic GetFactorS32 must be constexpr-capable.");

				static_assert(Factor::GetFactorU8<uint8_t>(1, 2) == UFactorScale8::SCALE_1X / 2,
					"Automatic GetFactorU8 must be constexpr-capable.");
				static_assert(Factor::GetFactorU16<uint16_t>(1, 2) == UFactorScale16::SCALE_1X / 2,
					"Automatic GetFactorU16 must be constexpr-capable.");
				static_assert(Factor::GetFactorU32<uint32_t>(1, 2) == UFactorScale32::SCALE_1X / 2,
					"Automatic GetFactorU32 must be constexpr-capable.");
				static_assert(Factor::Constexpr::GetFactorS8<int32_t>(-1, 2) == -8,
					"GetFactorS8 must represent negative half scale.");
				static_assert(Factor::Constexpr::GetFactorS16<int32_t>(-1, 2) == -128,
					"GetFactorS16 must represent negative half scale.");
				static_assert(Factor::Constexpr::GetFactorS32<int32_t>(-1, 2) == -32768,
					"GetFactorS32 must represent negative half scale.");
				static_assert(ScaleAliases::Constexpr::Scale(FACTORSCALE8_NEGATIVE_1X, int8_t(100)) == int8_t(-100),
					"Signed FactorScale must apply negative factors.");
				static_assert(ScaleAliases::Constexpr::Scale(FACTORSCALE16_NEGATIVE_1X, int16_t(-123)) == int16_t(123),
					"Signed FactorScale16 must apply negative factors.");
				static_assert(ScaleAliases::Constexpr::Scale(FACTORSCALE32_1X, int32_t(-12345)) == int32_t(-12345),
					"Signed FactorScale32 unit factor must preserve values.");

				static inline bool TestSignedUnsignedVariants()
				{
					bool pass = true;
					pass &= Factor::GetFactorU8<uint8_t>(1, 2) == UFACTOR_SCALE8_1X / 2;
					pass &= Factor::GetFactorU16<uint16_t>(1, 2) == UFACTOR_SCALE16_1X / 2;
					pass &= Factor::GetFactorU32<uint32_t>(1, 2) == UFACTOR_SCALE32_1X / 2;

					pass &= Factor::GetFactorS8<int32_t>(-1, 2) == factorscale8_t(-8);
					pass &= Factor::GetFactorS16<int32_t>(-1, 2) == factorscale16_t(-128);
					pass &= Factor::GetFactorS32<int32_t>(-1, 2) == factorscale32_t(-32768);
					pass &= Factor::GetFactorS8<int32_t>(1, -2) == factorscale8_t(-8);
					pass &= Factor::GetFactorS8<int32_t>(-8, 1) == FactorScale8::SCALE_MIN;

					pass &= ScaleAliases::Scale(factorscale8_t(0), int8_t(100)) == int8_t(0);
					pass &= ScaleAliases::Scale(FACTORSCALE8_NEGATIVE_1X, int8_t(-100)) == int8_t(100);
					pass &= ScaleAliases::Scale(FACTORSCALE16_NEGATIVE_1X, uint16_t(100)) == uint16_t(0);
					pass &= ScaleAliases::Scale(FACTORSCALE32_1X, int32_t(-12345)) == int32_t(-12345);

					if (pass)
					{
						Serial.println(F("Signed and unsigned FactorScale API tests PASSED."));
					}
					else
					{
						Serial.println(F("Signed and unsigned FactorScale API tests FAILED."));
					}
					return pass;
				}

				// Reference function for Scale8 (unsigned)
				static inline uint8_t RefScale8(const uint8_t value, const Scale8::factor_t factor)
				{
					return min((uint16_t)UINT8_MAX, (uint16_t)(((uint16_t)value * factor) / Scale8::SCALE_1X));
				}

				static inline uint16_t RefScale8(const uint16_t value, const Scale8::factor_t factor)
				{
					return min((uint32_t)UINT16_MAX, (uint32_t)(((uint32_t)value * factor) / Scale8::SCALE_1X));
				}

				static inline uint32_t RefScale8(const uint32_t value, const Scale8::factor_t factor)
				{
					return min((uint64_t)UINT32_MAX, (uint64_t)(((uint64_t)value * factor) / Scale8::SCALE_1X));
				}

				// Reference function for Scale8 (signed)
				static inline int8_t RefScale8(const int8_t value, const Scale8::factor_t factor)
				{
					return constrain((int16_t)(((int32_t)value * (int32_t)factor) / (int32_t)Scale8::SCALE_1X), (int16_t)INT8_MIN, (int16_t)INT8_MAX);
				}

				static inline int16_t RefScale8(const int16_t value, const Scale8::factor_t factor)
				{
					return constrain((int32_t)(((int32_t)value * (int32_t)factor) / (int32_t)Scale8::SCALE_1X), (int32_t)INT16_MIN, (int32_t)INT16_MAX);
				}

				static inline int32_t RefScale8(const int32_t value, const Scale8::factor_t factor)
				{
					return constrain((int64_t)(((int64_t)value * (int64_t)factor) / (int64_t)Scale8::SCALE_1X), (int64_t)INT32_MIN, (int64_t)INT32_MAX);
				}

				// Reference function for Scale16 (unsigned)
				static inline uint8_t RefScale16(const uint8_t value, const Scale16::factor_t factor)
				{
					return min((uint32_t)UINT8_MAX, (uint32_t)(((uint32_t)value * factor) / Scale16::SCALE_1X));
				}

				static inline uint16_t RefScale16(const uint16_t value, const Scale16::factor_t factor)
				{
					return min((uint32_t)UINT16_MAX, (uint32_t)(((uint32_t)value * factor) / Scale16::SCALE_1X));
				}

				static inline uint32_t RefScale16(const uint32_t value, const Scale16::factor_t factor)
				{
					return min((uint64_t)UINT32_MAX, (uint64_t)(((uint64_t)value * factor) / Scale16::SCALE_1X));
				}

				// Reference function for Scale16 (signed)
				static inline int8_t RefScale16(const int8_t value, const Scale16::factor_t factor)
				{
					return constrain((int16_t)(((int32_t)value * (int32_t)factor) / (int32_t)Scale16::SCALE_1X), (int16_t)INT8_MIN, (int16_t)INT8_MAX);
				}

				static inline int16_t RefScale16(const int16_t value, const Scale16::factor_t factor)
				{
					return constrain((int32_t)(((int32_t)value * (int32_t)factor) / (int32_t)Scale16::SCALE_1X), (int32_t)INT16_MIN, (int32_t)INT16_MAX);
				}

				static inline int32_t RefScale16(const int32_t value, const Scale16::factor_t factor)
				{
					return constrain((int64_t)(((int64_t)value * (int64_t)factor) / (int64_t)Scale16::SCALE_1X), (int64_t)INT32_MIN, (int64_t)INT32_MAX);
				}

				// Reference function for Scale32 (unsigned)
				static inline uint8_t RefScale32(const uint8_t value, const Scale32::factor_t factor)
				{
					return min((uint16_t)UINT8_MAX, (uint16_t)(((uint64_t)value * (uint64_t)factor) / (uint64_t)Scale32::SCALE_1X));
				}

				static inline uint16_t RefScale32(const uint16_t value, const Scale32::factor_t factor)
				{
					return min((uint32_t)UINT16_MAX, (uint32_t)(((uint64_t)value * (uint64_t)factor) / (uint64_t)Scale32::SCALE_1X));
				}

				static inline uint32_t RefScale32(const uint32_t value, const Scale32::factor_t factor)
				{
					return min((uint64_t)UINT32_MAX, (uint64_t)(((uint64_t)value * factor) / Scale32::SCALE_1X));
				}

				// Reference function for Scale32 (signed)
				static inline int8_t RefScale32(const int8_t value, const Scale32::factor_t factor)
				{
					return constrain((int16_t)(((int32_t)value * (int64_t)factor) / (int64_t)Scale32::SCALE_1X), (int16_t)INT8_MIN, (int16_t)INT8_MAX);
				}

				static inline int16_t RefScale32(const int16_t value, const Scale32::factor_t factor)
				{
					return constrain((int32_t)(((int64_t)value * (int64_t)factor) / (int64_t)Scale32::SCALE_1X), (int32_t)INT16_MIN, (int32_t)INT16_MAX);
				}

				static inline int32_t RefScale32(const int32_t value, const Scale32::factor_t factor)
				{
					return constrain((int64_t)(((int64_t)value * (int64_t)factor) / (int64_t)Scale32::SCALE_1X), (int64_t)INT32_MIN, (int64_t)INT32_MAX);
				}

				// Reference function for GetFactor (unsigned semantics)
				static inline Scale8::factor_t RefGetFactor8(uint8_t numerator, uint8_t denominator)
				{
					return (denominator == 0) ? Scale8::SCALE_1X
						: (numerator > denominator) ? Scale8::SCALE_1X
						: (Scale8::factor_t)(((uint16_t)numerator * Scale8::SCALE_1X) / denominator);
				}

				static inline Scale16::factor_t RefGetFactor16(uint8_t numerator, uint8_t denominator)
				{
					return (denominator == 0) ? Scale16::SCALE_1X
						: (numerator > denominator) ? Scale16::SCALE_1X
						: (Scale16::factor_t)(((uint32_t)numerator * Scale16::SCALE_1X) / denominator);
				}

				static inline Scale32::factor_t RefGetFactor32(uint8_t numerator, uint8_t denominator)
				{
					return (denominator == 0) ? Scale32::SCALE_1X
						: (numerator > denominator) ? Scale32::SCALE_1X
						: (Scale32::factor_t)(((uint64_t)numerator * Scale32::SCALE_1X) / denominator);
				}

				// Reference function for GetFactor (signed semantics)
				static inline Scale8::factor_t RefGetFactor8Signed(int32_t numerator, int32_t denominator)
				{
					if (numerator < 0) return Scale8::SCALE_MIN;
					if (denominator <= 0) return Scale8::SCALE_1X;
					if (numerator > denominator) return Scale8::SCALE_1X;
					return (Scale8::factor_t)(((int32_t)numerator * (int32_t)Scale8::SCALE_1X) / (int32_t)denominator);
				}

				static inline Scale16::factor_t RefGetFactor16Signed(int32_t numerator, int32_t denominator)
				{
					if (numerator < 0) return Scale16::SCALE_MIN;
					if (denominator <= 0) return Scale16::SCALE_1X;
					if (numerator > denominator) return Scale16::SCALE_1X;
					return (Scale16::factor_t)(((int64_t)numerator * (int64_t)Scale16::SCALE_1X) / (int64_t)denominator);
				}

				static inline Scale32::factor_t RefGetFactor32Signed(int32_t numerator, int32_t denominator)
				{
					if (numerator < 0) return Scale32::SCALE_MIN;
					if (denominator <= 0) return Scale32::SCALE_1X;
					if (numerator > denominator) return Scale32::SCALE_1X;
					return (Scale32::factor_t)(((int64_t)numerator * (int64_t)Scale32::SCALE_1X) / (int64_t)denominator);
				}

				template<typename T, typename factor_t>
				static inline T RefSignedFactorScale(const T value, const factor_t factor, const uint8_t shifts)
				{
					const int64_t product = static_cast<int64_t>(value) * static_cast<int64_t>(factor);
					const int64_t unit = static_cast<int64_t>(1) << shifts;
					const int64_t scaled = product >= 0 ? product / unit : -((-product + unit - 1) / unit);
					return static_cast<T>(LimitValue<int64_t>(scaled,
						static_cast<int64_t>(TypeTraits::TypeLimits::type_limits<T>::Min()),
						static_cast<int64_t>(TypeTraits::TypeLimits::type_limits<T>::Max())));
				}

				template<typename T, typename factor_t>
				static inline factor_t RefGetFactorSigned(const T numerator, const T denominator,
					const factor_t scaleUnit, const factor_t minFactor, const factor_t maxFactor)
				{
					if (denominator == 0)
						return scaleUnit;

					const int64_t factor = (static_cast<int64_t>(numerator) * scaleUnit) / static_cast<int64_t>(denominator);
					return static_cast<factor_t>(LimitValue<int64_t>(factor, minFactor, maxFactor));
				}

				template<typename T, typename factor_t>
				static inline bool CheckSignedFactorScaleSamples(const T* values, const size_t valueCount,
					const factor_t* factors, const size_t factorCount, const uint8_t shifts)
				{
					bool pass = true;
					for (size_t valueIndex = 0; valueIndex < valueCount; ++valueIndex)
					{
						for (size_t factorIndex = 0; factorIndex < factorCount; ++factorIndex)
						{
							const T value = values[valueIndex];
							const factor_t factor = factors[factorIndex];
							const T reference = RefSignedFactorScale(value, factor, shifts);
							const T constexprResult = ScaleAliases::Constexpr::Scale(factor, value);
							const T runtimeResult = ScaleAliases::Runtime::Scale(factor, value);
							const T automaticResult = ScaleAliases::Scale(factor, value);
							if (constexprResult != reference || runtimeResult != reference || automaticResult != reference)
							{
								Serial.print(F("Signed FactorScale mismatch: value="));
								Serial.print(value);
								Serial.print(F(" factor="));
								Serial.print(factor);
								Serial.print(F(" constexpr="));
								Serial.print(constexprResult);
								Serial.print(F(" runtime="));
								Serial.print(runtimeResult);
								Serial.print(F(" auto="));
								Serial.print(automaticResult);
								Serial.print(F(" ref="));
								Serial.println(reference);
								pass = false;
							}
						}
					}
					return pass;
				}

				template<typename T>
				static inline bool CheckSignedGetFactorSample(const T numerator, const T denominator)
				{
					bool pass = true;

					const factorscale8_t reference8 = RefGetFactorSigned(numerator, denominator,
						FactorScale8::SCALE_UNIT, FactorScale8::SCALE_MIN, FactorScale8::SCALE_MAX);
					const factorscale8_t constexpr8 = Factor::Constexpr::GetFactorS8<T>(numerator, denominator);
					const factorscale8_t runtime8 = Factor::Runtime::GetFactorS8<T>(numerator, denominator);
					const factorscale8_t automatic8 = Factor::GetFactorS8<T>(numerator, denominator);

					const factorscale16_t reference16 = RefGetFactorSigned(numerator, denominator,
						FactorScale16::SCALE_UNIT, FactorScale16::SCALE_MIN, FactorScale16::SCALE_MAX);
					const factorscale16_t constexpr16 = Factor::Constexpr::GetFactorS16<T>(numerator, denominator);
					const factorscale16_t runtime16 = Factor::Runtime::GetFactorS16<T>(numerator, denominator);
					const factorscale16_t automatic16 = Factor::GetFactorS16<T>(numerator, denominator);

					const factorscale32_t reference32 = RefGetFactorSigned(numerator, denominator,
						FactorScale32::SCALE_UNIT, FactorScale32::SCALE_MIN, FactorScale32::SCALE_MAX);
					const factorscale32_t constexpr32 = Factor::Constexpr::GetFactorS32<T>(numerator, denominator);
					const factorscale32_t runtime32 = Factor::Runtime::GetFactorS32<T>(numerator, denominator);
					const factorscale32_t automatic32 = Factor::GetFactorS32<T>(numerator, denominator);

					if (constexpr8 != reference8 || runtime8 != reference8 || automatic8 != reference8
						|| constexpr16 != reference16 || runtime16 != reference16 || automatic16 != reference16
						|| constexpr32 != reference32 || runtime32 != reference32 || automatic32 != reference32)
					{
						Serial.print(F("Signed GetFactor API mismatch: numerator="));
						Serial.print(numerator);
						Serial.print(F(" denominator="));
						Serial.println(denominator);
						pass = false;
					}
					return pass;
				}

				static inline bool TestSignedFactorScaleSampleMatrix()
				{
					const int8_t signedValues8[] = { INT8_MIN, -65, -1, 0, 1, 63, INT8_MAX };
					const uint8_t unsignedValues8[] = { 0, 1, 127, UINT8_MAX };
					const int16_t signedValues16[] = { INT16_MIN, -16384, -1, 0, 1, 16383, INT16_MAX };
					const uint16_t unsignedValues16[] = { 0, 1, 32767, UINT16_MAX };
					const int32_t signedValues32[] = { INT32_MIN, INT32_MIN / 2, -1, 0, 1, INT32_MAX / 2, INT32_MAX };
					const uint32_t unsignedValues32[] = { 0, 1, UINT32_MAX / 2, UINT32_MAX };

					const factorscale8_t factors8[] = { FactorScale8::SCALE_MIN, -FactorScale8::SCALE_UNIT,
						factorscale8_t(-FactorScale8::SCALE_UNIT / 2), factorscale8_t(-1), factorscale8_t(0), factorscale8_t(1),
						factorscale8_t(FactorScale8::SCALE_UNIT / 2), FactorScale8::SCALE_UNIT, FactorScale8::SCALE_MAX };
					const factorscale16_t factors16[] = { FactorScale16::SCALE_MIN, -FactorScale16::SCALE_UNIT,
						factorscale16_t(-FactorScale16::SCALE_UNIT / 2), factorscale16_t(-1), factorscale16_t(0), factorscale16_t(1),
						factorscale16_t(FactorScale16::SCALE_UNIT / 2), FactorScale16::SCALE_UNIT, FactorScale16::SCALE_MAX };
					const factorscale32_t factors32[] = { FactorScale32::SCALE_MIN, -FactorScale32::SCALE_UNIT,
						factorscale32_t(-FactorScale32::SCALE_UNIT / 2), factorscale32_t(-1), factorscale32_t(0), factorscale32_t(1),
						factorscale32_t(FactorScale32::SCALE_UNIT / 2), FactorScale32::SCALE_UNIT, FactorScale32::SCALE_MAX };

					bool pass = true;
					pass &= CheckSignedFactorScaleSamples(signedValues8, 7, factors8, 9, 4);
					pass &= CheckSignedFactorScaleSamples(unsignedValues8, 4, factors8, 9, 4);
					pass &= CheckSignedFactorScaleSamples(signedValues16, 7, factors8, 9, 4);
					pass &= CheckSignedFactorScaleSamples(unsignedValues16, 4, factors8, 9, 4);
					pass &= CheckSignedFactorScaleSamples(signedValues32, 7, factors8, 9, 4);
					pass &= CheckSignedFactorScaleSamples(unsignedValues32, 4, factors8, 9, 4);

					pass &= CheckSignedFactorScaleSamples(signedValues8, 7, factors16, 9, 8);
					pass &= CheckSignedFactorScaleSamples(unsignedValues8, 4, factors16, 9, 8);
					pass &= CheckSignedFactorScaleSamples(signedValues16, 7, factors16, 9, 8);
					pass &= CheckSignedFactorScaleSamples(unsignedValues16, 4, factors16, 9, 8);
					pass &= CheckSignedFactorScaleSamples(signedValues32, 7, factors16, 9, 8);
					pass &= CheckSignedFactorScaleSamples(unsignedValues32, 4, factors16, 9, 8);

					pass &= CheckSignedFactorScaleSamples(signedValues8, 7, factors32, 9, 16);
					pass &= CheckSignedFactorScaleSamples(unsignedValues8, 4, factors32, 9, 16);
					pass &= CheckSignedFactorScaleSamples(signedValues16, 7, factors32, 9, 16);
					pass &= CheckSignedFactorScaleSamples(unsignedValues16, 4, factors32, 9, 16);
					pass &= CheckSignedFactorScaleSamples(signedValues32, 7, factors32, 9, 16);
					pass &= CheckSignedFactorScaleSamples(unsignedValues32, 4, factors32, 9, 16);

					if (pass)
					{
						Serial.println(F("Signed FactorScale sample matrix tests PASSED."));
					}
					else
					{
						Serial.println(F("Signed FactorScale sample matrix tests FAILED."));
					}
					return pass;
				}

				static inline bool TestSignedFactorScale8Exhaustive()
				{
					uint32_t errorCount = 0;
					for (int16_t value = INT8_MIN; value <= INT8_MAX; ++value)
					{
						for (int16_t factorValue = INT8_MIN; factorValue <= INT8_MAX; ++factorValue)
						{
							const int8_t typedValue = static_cast<int8_t>(value);
							const factorscale8_t factor = static_cast<factorscale8_t>(factorValue);
							if (ScaleAliases::Scale(factor, typedValue) != RefSignedFactorScale(typedValue, factor, 4))
								errorCount++;
						}
					}
					if (errorCount == 0)
						Serial.println(F("Signed FactorScale8 exhaustive tests PASSED."));
					else
					{
						Serial.print(F("Signed FactorScale8 exhaustive tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				static inline bool TestSignedGetFactor8Exhaustive()
				{
					uint32_t errorCount = 0;
					for (int16_t numeratorValue = INT8_MIN; numeratorValue <= INT8_MAX; ++numeratorValue)
					{
						for (int16_t denominatorValue = INT8_MIN; denominatorValue <= INT8_MAX; ++denominatorValue)
						{
							const int8_t numerator = static_cast<int8_t>(numeratorValue);
							const int8_t denominator = static_cast<int8_t>(denominatorValue);
							const factorscale8_t result = Factor::GetFactorS8<int8_t>(numerator, denominator);
							const factorscale8_t reference = RefGetFactorSigned(numerator, denominator,
								FactorScale8::SCALE_UNIT, FactorScale8::SCALE_MIN, FactorScale8::SCALE_MAX);
							if (result != reference)
								errorCount++;
						}
					}
					if (errorCount == 0)
						Serial.println(F("Signed GetFactor8 exhaustive tests PASSED."));
					else
					{
						Serial.print(F("Signed GetFactor8 exhaustive tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				static inline bool TestSignedGetFactorWideInputRegression()
				{
					const int32_t signedNumerators[] = { INT32_MIN, -1000, -1, 0, 1, 1000, INT32_MAX };
					const int32_t signedDenominators[] = { INT32_MIN, -1, 0, 1, 2, INT32_MAX };
					const uint32_t unsignedNumerators[] = { 0, 1, UINT32_MAX / 2, UINT32_MAX };
					const uint32_t unsignedDenominators[] = { 0, 1, 2, UINT32_MAX / 2, UINT32_MAX };
					bool pass = true;

					for (size_t n = 0; n < sizeof(signedNumerators) / sizeof(signedNumerators[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(signedDenominators) / sizeof(signedDenominators[0]); ++d)
						{
							pass &= CheckSignedGetFactorSample(signedNumerators[n], signedDenominators[d]);
						}
					}

					for (size_t n = 0; n < sizeof(unsignedNumerators) / sizeof(unsignedNumerators[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(unsignedDenominators) / sizeof(unsignedDenominators[0]); ++d)
						{
							pass &= CheckSignedGetFactorSample(unsignedNumerators[n], unsignedDenominators[d]);
						}
					}

					if (pass)
					{
						Serial.println(F("Signed GetFactor wide-input regression tests PASSED."));
					}
					else
					{
						Serial.println(F("Signed GetFactor wide-input regression tests FAILED."));
					}
					return pass;
				}

				static inline bool TestSignedFactorScale16Exhaustive8()
				{
					uint32_t errorCount = 0;
					for (int16_t value = INT8_MIN; value <= INT8_MAX; ++value)
					{
						for (int32_t factorValue = INT16_MIN; factorValue <= INT16_MAX; ++factorValue)
						{
							const int8_t typedValue = static_cast<int8_t>(value);
							const factorscale16_t factor = static_cast<factorscale16_t>(factorValue);
							if (ScaleAliases::Scale(factor, typedValue) != RefSignedFactorScale(typedValue, factor, 8))
								errorCount++;
						}
					}
					if (errorCount == 0)
						Serial.println(F("Signed FactorScale16 exhaustive tests PASSED."));
					else
					{
						Serial.print(F("Signed FactorScale16 exhaustive tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				static inline bool TestSignedGetFactor16Exhaustive8()
				{
					uint32_t errorCount = 0;
					for (int16_t numeratorValue = INT8_MIN; numeratorValue <= INT8_MAX; ++numeratorValue)
					{
						for (int16_t denominatorValue = INT8_MIN; denominatorValue <= INT8_MAX; ++denominatorValue)
						{
							const int8_t numerator = static_cast<int8_t>(numeratorValue);
							const int8_t denominator = static_cast<int8_t>(denominatorValue);
							const factorscale16_t result = Factor::GetFactorS16<int8_t>(numerator, denominator);
							const factorscale16_t reference = RefGetFactorSigned(numerator, denominator,
								FactorScale16::SCALE_UNIT, FactorScale16::SCALE_MIN, FactorScale16::SCALE_MAX);
							if (result != reference)
								errorCount++;
						}
					}
					if (errorCount == 0)
						Serial.println(F("Signed GetFactor16 exhaustive tests PASSED."));
					else
					{
						Serial.print(F("Signed GetFactor16 exhaustive tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				static_assert(Scale8::GetFactorConstexpr<uint8_t>(1, 2) == Scale8::SCALE_1X / 2,
					"Class Scale8 GetFactorConstexpr must remain constexpr-capable.");
				static_assert(Scale16::GetFactorConstexpr<uint8_t>(1, 2) == Scale16::SCALE_1X / 2,
					"Class Scale16 GetFactorConstexpr must remain constexpr-capable.");
				static_assert(Scale32::GetFactorConstexpr<uint8_t>(1, 2) == Scale32::SCALE_1X / 2,
					"Class Scale32 GetFactorConstexpr must remain constexpr-capable.");
				static_assert(Scale8::GetFactor<uint8_t>(1, 2) == Scale8::SCALE_1X / 2,
					"Class Scale8 automatic GetFactor must remain constexpr-capable.");
				static_assert(Scale16::GetFactor<uint8_t>(1, 2) == Scale16::SCALE_1X / 2,
					"Class Scale16 automatic GetFactor must remain constexpr-capable.");
				static_assert(Scale32::GetFactor<uint8_t>(1, 2) == Scale32::SCALE_1X / 2,
					"Class Scale32 automatic GetFactor must remain constexpr-capable.");
				static_assert(Factor::Constexpr::GetFactor8<uint8_t>(1, 2) == Scale8::SCALE_1X / 2,
					"Constexpr Scale8 GetFactor must remain constexpr-capable.");
				static_assert(Factor::Constexpr::GetFactor16<uint8_t>(1, 2) == Scale16::SCALE_1X / 2,
					"Constexpr Scale16 GetFactor must remain constexpr-capable.");
				static_assert(Factor::Constexpr::GetFactor32<uint8_t>(1, 2) == Scale32::SCALE_1X / 2,
					"Constexpr Scale32 GetFactor must remain constexpr-capable.");
				static_assert(Factor::GetFactor8<uint8_t>(1, 2) == Scale8::SCALE_1X / 2,
					"Automatic Scale8 GetFactor must remain constexpr-capable.");
				static_assert(Factor::GetFactor16<uint8_t>(1, 2) == Scale16::SCALE_1X / 2,
					"Automatic Scale16 GetFactor must remain constexpr-capable.");
				static_assert(Factor::GetFactor32<uint8_t>(1, 2) == Scale32::SCALE_1X / 2,
					"Automatic Scale32 GetFactor must remain constexpr-capable.");

				// Exhaustive test for Scale8::factor_t with uint8_t values
				static inline bool TestScale8Exhaustive8()
				{
					Serial.println(F("Starting exhaustive Scale8 (8-bit value) tests..."));

					uint32_t errorCount = 0;
					for (uint16_t v = 0; v <= UINT8_MAX; v++)
					{
						for (uint16_t r = 1; r <= UINT8_MAX; r++)
						{
							const uint8_t value = (uint8_t)v;
							const Scale8::factor_t factor = (Scale8::factor_t)r;
							const uint8_t result = Scale8::Scale(factor, value);
							const uint8_t refResult = RefScale8(value, factor);
							if (result != refResult)
							{
								Serial.print(F("Scale8 error: value="));
								Serial.print(value);
								Serial.print(F(" factor="));
								Serial.print(factor);
								Serial.print(F(" result="));
								Serial.print(result);
								Serial.print(F(" ref="));
								Serial.println(refResult);
								errorCount++;
							}
						}
						if ((v % 16) == 0)
						{
							Serial.print(F("Scale8 progress: "));
							Serial.print(v);
							Serial.println(F(" values tested..."));
						}
					}
					if (errorCount == 0)
					{
						Serial.println(F("All Scale8 (8-bit value) tests PASSED."));
					}
					else
					{
						Serial.print(F("Scale8 (8-bit value) tests FAILED. Errors: "));
						Serial.println(errorCount);
					}

					return errorCount == 0;
				}

				// Exhaustive test for Scale16::factor_t with uint8_t values
				static inline bool TestScale16Exhaustive8()
				{
					Serial.println(F("Starting exhaustive Scale16 (8-bit value) tests..."));

					uint32_t errorCount = 0;
					for (uint16_t v = 0; v <= UINT8_MAX; v++)
					{
						for (uint32_t r = 1; r <= UINT16_MAX; r++)
						{
							const uint8_t value = (uint8_t)v;
							const Scale16::factor_t factor = (Scale16::factor_t)r;
							const uint8_t result = Scale16::Scale(factor, value);
							const uint8_t refResult = RefScale16(value, factor);
							if (result != refResult)
							{
								Serial.print(F("Scale16 error: value="));
								Serial.print(value);
								Serial.print(F(" factor="));
								Serial.print(factor);
								Serial.print(F(" result="));
								Serial.print(result);
								Serial.print(F(" ref="));
								Serial.println(refResult);
								errorCount++;
							}
						}
						if ((v % 16) == 0)
						{
							Serial.print(F("Scale16 progress: "));
							Serial.print(v);
							Serial.println(F(" values tested..."));
						}
					}
					if (errorCount == 0)
					{
						Serial.println(F("All Scale16 (8-bit value) tests PASSED."));
					}
					else
					{
						Serial.print(F("Scale16 (8-bit value) tests FAILED. Errors: "));
						Serial.println(errorCount);
					}

					return errorCount == 0;
				}

				// Signed tests ported from Test2: Scale8
				static inline bool TestScale8SignedValues()
				{
					Serial.println(F("Testing Scale8 with signed values..."));

					uint32_t errorCount = 0;
					const int8_t testValues[] = { INT8_MIN, -64, -1, 0, 1, 64, INT8_MAX };
					const uint8_t testFactors[] = { 1, 8, 16, Scale8::SCALE_1X, 200, 255 };

					for (int8_t value : testValues)
					{
						for (uint8_t factor : testFactors)
						{
							const int8_t result = Scale8::Scale(factor, value);
							const int8_t refResult = RefScale8(value, factor);

							if (result != refResult)
							{
								Serial.print(F("Scale8 signed error: value="));
								Serial.print(value);
								Serial.print(F(" factor="));
								Serial.print(factor);
								Serial.print(F(" result="));
								Serial.print(result);
								Serial.print(F(" ref="));
								Serial.println(refResult);
								errorCount++;
							}
						}
					}

					if (errorCount == 0)
						Serial.println(F("All Scale8 signed tests PASSED."));
					else
					{
						Serial.print(F("Scale8 signed tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				// Signed tests ported from Test2: Scale16
				static inline bool TestScale16SignedSample()
				{
					Serial.println(F("Testing Scale16 with signed values..."));

					uint32_t errorCount = 0;
					const uint16_t testFactors[] = { 1, 256, Scale16::SCALE_1X, 40000, 65535 };

					const int32_t steps = 100;
					for (uint16_t factor : testFactors)
					{
						for (int32_t i = 0; i <= steps; i++)
						{
							const int16_t value = (int16_t)((((int32_t)i * INT16_MAX) / steps) - (INT16_MAX / 2));
							const int16_t result = Scale16::Scale(factor, value);
							const int16_t refResult = RefScale16(value, factor);

							if (result != refResult)
							{
								Serial.print(F("Scale16 signed error: value="));
								Serial.print(value);
								Serial.print(F(" factor="));
								Serial.print(factor);
								Serial.print(F(" result="));
								Serial.print(result);
								Serial.print(F(" ref="));
								Serial.println(refResult);
								errorCount++;
							}
						}
					}

					if (errorCount == 0)
						Serial.println(F("All Scale16 signed tests PASSED."));
					else
					{
						Serial.print(F("Scale16 signed tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				// Sampled test for Scale8 with uint8_t, uint16_t and uint32_t values
				template<uint32_t MaxIterations = 50000>
				static inline bool TestScale8Sample()
				{
					const uint32_t iterations = MaxValue<uint32_t>(2, min(MaxIterations, (uint32_t)UINT16_MAX));

					Serial.println(F("Starting sampled Scale8 tests..."));

					uint32_t errorCount = 0;

					for (uint16_t r = 1; r <= UINT8_MAX; r++)
					{
						const Scale8::factor_t factor8 = (Scale8::factor_t)r;

						for (uint32_t i = 0; i <= iterations; i++)
						{
							const uint32_t value32 = (uint32_t)(((uint64_t)i * UINT32_MAX) / (iterations - 1));
							const uint16_t value16 = value32 >> 16;
							const uint8_t value8 = value16 >> 8;

							const uint8_t result8 = Scale8::Scale(factor8, value8);
							const uint8_t refResult8 = RefScale8(value8, factor8);

							const uint16_t result16 = Scale8::Scale(factor8, value16);
							const uint16_t refResult16 = RefScale8(value16, factor8);

							const uint32_t result32 = Scale8::Scale(factor8, value32);
							const uint32_t refResult32 = RefScale8(value32, factor8);

							if (result8 != refResult8
								|| result16 != refResult16
								|| result32 != refResult32)
							{
								Serial.print(F("Scale8 error: factor="));
								Serial.print(factor8);
								Serial.print(F(" value="));
								if (result8 != refResult8)
								{
									Serial.print(F(" result8="));
									Serial.print(result8);
									Serial.print(F(" ref="));
									Serial.println(refResult8);
								}
								if (result16 != refResult16)
								{
									Serial.print(F(" result16="));
									Serial.print(result16);
									Serial.print(F(" ref="));
									Serial.println(refResult16);
								}
								if (result32 != refResult32)
								{
									Serial.print(F(" result32="));
									Serial.print(result32);
									Serial.print(F(" ref="));
									Serial.println(refResult32);
								}
								errorCount++;
							}
						}

						if ((r % 16) == 0)
						{
							Serial.print(F("Scale8 progress: "));
							Serial.print(r);
							Serial.println(F(" factors tested..."));
						}
					}

					if (errorCount == 0)
					{
						Serial.println(F("All Scale8 tests PASSED."));
					}
					else
					{
						Serial.print(F("Scale8 tests FAILED. Errors: "));
						Serial.println(errorCount);
					}

					return errorCount == 0;
				}

				// Sampled test for Scale16 with uint8_t, uint16_t, and uint32_t values
				template<uint32_t MaxIterations = 50000>
				static inline bool TestScale16Sample()
				{
					const uint32_t iterations = MaxValue<uint32_t>(2, min(MaxIterations, (uint32_t)UINT16_MAX));

					Serial.println(F("Starting sampled Scale16 tests..."));

					uint32_t errorCount = 0;

					for (uint32_t r = 1; r <= iterations; r++)
					{
						const Scale16::factor_t factor16 = (uint32_t)(((uint64_t)r * UINT16_MAX) / (iterations - 1));

						for (uint32_t i = 0; i <= iterations; i++)
						{
							const uint32_t value32 = (uint32_t)(((uint64_t)i * UINT32_MAX) / (iterations - 1));
							const uint16_t value16 = value32 >> 16;
							const uint8_t value8 = value16 >> 8;

							const uint8_t result8 = Scale16::Scale(factor16, value8);
							const uint8_t refResult8 = RefScale16(value8, factor16);

							const uint16_t result16 = Scale16::Scale(factor16, value16);
							const uint16_t refResult16 = RefScale16(value16, factor16);

							const uint32_t result32 = Scale16::Scale(factor16, value32);
							const uint32_t refResult32 = RefScale16(value32, factor16);

							if (result8 != refResult8 || result16 != refResult16 || result32 != refResult32)
							{
								Serial.print(F("Scale16 error: factor="));
								Serial.print(factor16);
								Serial.print(F(" value="));
								if (result8 != refResult8)
								{
									Serial.print(F(" result8="));
									Serial.print(result8);
									Serial.print(F(" ref="));
									Serial.println(refResult8);
								}
								if (result16 != refResult16)
								{
									Serial.print(F(" result16="));
									Serial.print(result16);
									Serial.print(F(" ref="));
									Serial.println(refResult16);
								}
								if (result32 != refResult32)
								{
									Serial.print(F(" result32="));
									Serial.print(result32);
									Serial.print(F(" ref="));
									Serial.println(refResult32);
								}
								errorCount++;
							}
						}

						if ((r % 256) == 0)
						{
							Serial.print(F("Scale16 progress: "));
							Serial.print(r);
							Serial.println(F(" factors tested..."));
						}
					}

					if (errorCount == 0)
					{
						Serial.println(F("All Scale16 tests PASSED."));
					}
					else
					{
						Serial.print(F("Scale16 tests FAILED. Errors: "));
						Serial.println(errorCount);
					}

					return errorCount == 0;
				}

				// Sampled tests for Scale32 (unsigned and signed) - ported from Test2
				template<uint32_t MaxIterations = 1000>
				static inline bool TestScale32Sample()
				{
					const uint32_t iterations = min(MaxIterations, (uint32_t)1000);
					Serial.println(F("Starting sampled Scale32 tests..."));

					uint32_t errorCount = 0;

					const uint32_t testFactors[] = { 1u, 256u, Scale32::SCALE_1X, 1000000000u, UINT32_MAX };

					for (uint32_t factor : testFactors)
					{
						for (uint32_t i = 0; i < iterations; i += MaxValue<uint32_t>(1, iterations / 50))
						{
							const uint32_t value32 = (uint32_t)((uint64_t)i * (UINT32_MAX / iterations));
							const uint16_t value16 = (uint16_t)((uint32_t)i * (UINT16_MAX / iterations));
							const uint8_t value8 = (uint8_t)((uint32_t)i * (UINT8_MAX / iterations));

							const uint8_t result8 = Scale32::Scale(factor, value8);
							const uint8_t refResult8 = RefScale32(value8, factor);
							const uint16_t result16 = Scale32::Scale(factor, value16);
							const uint16_t refResult16 = RefScale32(value16, factor);
							const uint32_t result32 = Scale32::Scale(factor, value32);
							const uint32_t refResult32 = RefScale32(value32, factor);

							if (result8 != refResult8 || result16 != refResult16 || result32 != refResult32)
							{
								Serial.print(F("Scale32 error: factor="));
								Serial.print(factor);
								if (result8 != refResult8)
								{
									Serial.print(F(" value8="));
									Serial.print(value8);
									Serial.print(F(" result8="));
									Serial.print(result8);
									Serial.print(F(" ref8="));
									Serial.print(refResult8);
								}
								if (result16 != refResult16)
								{
									Serial.print(F(" value16="));
									Serial.print(value16);
									Serial.print(F(" result16="));
									Serial.print(result16);
									Serial.print(F(" ref16="));
									Serial.print(refResult16);
								}
								if (result32 != refResult32)
								{
									Serial.print(F(" value32="));
									Serial.print(value32);
									Serial.print(F(" result32="));
									Serial.print(result32);
									Serial.print(F(" ref32="));
									Serial.print(refResult32);
								}
								Serial.println();
								errorCount++;
							}

							// Signed path
							const int32_t signedValue = (int32_t)((int64_t)i * (INT32_MAX / iterations) - (INT32_MAX / 2));
							{
								const int32_t sResult = Scale32::Scale(factor, signedValue);
								const int32_t sRef = RefScale32(signedValue, factor);
								if (sResult != sRef)
								{
									Serial.print(F("Scale32 signed error: factor="));
									Serial.print(factor);
									Serial.print(F(" value="));
									Serial.print(signedValue);
									Serial.print(F(" result="));
									Serial.print(sResult);
									Serial.print(F(" ref="));
									Serial.println(sRef);
									errorCount++;
								}
							}
						}
						Serial.print(F("Scale32 factor "));
						Serial.print(factor);
						Serial.println(F(" tested"));
					}

					if (errorCount == 0)
						Serial.println(F("All Scale32 tests PASSED."));
					else
					{
						Serial.print(F("Scale32 tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				// GetFactor tests with signed semantics (ported)
				static inline bool TestScale8GetFactorSigned()
				{
					Serial.println(F("Testing Scale8 GetFactor (signed inputs)..."));
					uint32_t errorCount = 0;

					const int32_t nums[] = { -10, 0, 1, 10, 50, 100, 200 };
					const int32_t dens[] = { -10, 0, 1, 10, 50, 100, 200 };

					for (int32_t n : nums)
					{
						for (int32_t d : dens)
						{
							if (d > 0 && n > d)
								continue;

							const uint8_t res = Scale8::GetFactor(n, d);
							const uint8_t ref = RefGetFactor8Signed(n, d);
							if (res != ref)
							{
								Serial.print(F("Scale8 GetFactor(signed) error: num="));
								Serial.print(n);
								Serial.print(F(" denom="));
								Serial.print(d);
								Serial.print(F(" result="));
								Serial.print(res);
								Serial.print(F(" ref="));
								Serial.println(ref);
								errorCount++;
							}
						}
					}

					if (errorCount == 0) Serial.println(F("All Scale8 GetFactor(signed) tests PASSED."));
					else { Serial.print(F("Scale8 GetFactor(signed) tests FAILED. Errors: ")); Serial.println(errorCount); }
					return errorCount == 0;
				}

				static inline bool TestScale16GetFactorSigned()
				{
					Serial.println(F("Testing Scale16 GetFactor (signed inputs)..."));
					uint32_t errorCount = 0;

					const int32_t nums[] = { -100, 0, 1, 100, 500, 1000, 2000 };
					const int32_t dens[] = { -100, 0, 1, 100, 500, 1000, 2000 };

					for (int32_t n : nums)
					{
						for (int32_t d : dens)
						{
							if (d > 0 && n > d)
								continue;

							const uint16_t res = Scale16::GetFactor(n, d);
							const uint16_t ref = RefGetFactor16Signed(n, d);
							if (res != ref)
							{
								Serial.print(F("Scale16 GetFactor(signed) error: num="));
								Serial.print(n);
								Serial.print(F(" denom="));
								Serial.print(d);
								Serial.print(F(" result="));
								Serial.print(res);
								Serial.print(F(" ref="));
								Serial.println(ref);
								errorCount++;
							}
						}
					}

					if (errorCount == 0) Serial.println(F("All Scale16 GetFactor(signed) tests PASSED."));
					else { Serial.print(F("Scale16 GetFactor(signed) tests FAILED. Errors: ")); Serial.println(errorCount); }
					return errorCount == 0;
				}

				static inline bool TestScale32GetFactor()
				{
					Serial.println(F("Testing Scale32 GetFactor (signed inputs)..."));
					uint32_t errorCount = 0;

					const int32_t nums[] = { -1000, 0, 1, 1000, 10000, 1000000, INT32_MAX };
					const int32_t dens[] = { -1000, 0, 1, 1000, 10000, 1000000, INT32_MAX };

					for (int32_t n : nums)
					{
						for (int32_t d : dens)
						{
							if (d > 0 && n > d)
								continue;

							const uint32_t res = Scale32::GetFactor(n, d);
							const uint32_t ref = RefGetFactor32Signed(n, d);
							if (res != ref)
							{
								Serial.print(F("Scale32 GetFactor error: num="));
								Serial.print(n);
								Serial.print(F(" denom="));
								Serial.print(d);
								Serial.print(F(" result="));
								Serial.print(res);
								Serial.print(F(" ref="));
								Serial.println(ref);
								errorCount++;
							}
						}
					}

					if (errorCount == 0) Serial.println(F("All Scale32 GetFactor tests PASSED."));
					else { Serial.print(F("Scale32 GetFactor tests FAILED. Errors: ")); Serial.println(errorCount); }
					return errorCount == 0;
				}

				// Edge cases for Scale32 (ported)
				static inline bool TestScale32EdgeCases()
				{
					Serial.println(F("Testing Scale32 edge cases..."));

					uint32_t errorCount = 0;

					const uint32_t scale32Factors[] = { Scale32::SCALE_MIN, Scale32::SCALE_1X, Scale32::SCALE_MAX };
					for (uint32_t factor : scale32Factors)
					{
						const uint32_t testValue = UINT32_MAX;
						const uint32_t result = Scale32::Scale(factor, testValue);
						const uint32_t refResult = RefScale32(testValue, factor);
						if (result != refResult)
						{
							Serial.print(F("Scale32 edge case error: value="));
							Serial.print(testValue);
							Serial.print(F(" factor="));
							Serial.print(factor);
							Serial.print(F(" result="));
							Serial.print(result);
							Serial.print(F(" ref="));
							Serial.println(refResult);
							errorCount++;
						}
					}

					if (errorCount == 0)
						Serial.println(F("All Scale32 edge case tests PASSED."));
					else
					{
						Serial.print(F("Scale32 edge case tests FAILED. Errors: "));
						Serial.println(errorCount);
					}
					return errorCount == 0;
				}

				// Exhaustive test for GetFactor for all 255*255 combinations of numerator/denominator.
				static inline bool TestGetFactorExhaustive8()
				{
					Serial.println(F("Starting exhaustive GetFactor (8-bit inputs) tests..."));

					uint32_t errorCount = 0;
					for (uint16_t n = 1; n <= UINT8_MAX; n++)
					{
						for (uint16_t d = 1; d <= UINT8_MAX; d++)
						{
							const uint8_t numerator = (uint8_t)n;
							const uint8_t denominator = (uint8_t)d;
							if (numerator > denominator)
								continue;

							const Scale8::factor_t result8 = Scale8::GetFactor(numerator, denominator);
							const Scale8::factor_t refResult8 = RefGetFactor8(numerator, denominator);

							const Scale16::factor_t result16 = Scale16::GetFactor(numerator, denominator);
							const Scale16::factor_t refResult16 = RefGetFactor16(numerator, denominator);

							const Scale32::factor_t result32 = Scale32::GetFactor(numerator, denominator);
							const Scale32::factor_t refResult32 = RefGetFactor32(numerator, denominator);

							if (result8 != refResult8
								|| result16 != refResult16
								|| result32 != refResult32)
							{
								Serial.print(F("GetFactor error: numerator="));
								Serial.print(numerator);
								Serial.print(F(" denominator="));
								Serial.print(denominator);
								if (result8 != refResult8)
								{
									Serial.print(F(" result8="));
									Serial.print(result8);
									Serial.print(F(" ref="));
									Serial.println(refResult8);
								}
								if (result16 != refResult16)
								{
									Serial.print(F(" result16="));
									Serial.print(result16);
									Serial.print(F(" ref="));
									Serial.println(refResult16);
								}
								if (result32 != refResult32)
								{
									Serial.print(F(" result32="));
									Serial.print(result32);
									Serial.print(F(" ref="));
									Serial.println(refResult32);
								}
								errorCount++;
							}
						}
						if ((n % 16) == 0)
						{
							Serial.print(F("GetFactor progress: "));
							Serial.print(n);
							Serial.println(F(" numerators tested..."));
						}
					}
					if (errorCount == 0)
					{
						Serial.println(F("All GetFactor (8-bit inputs) tests PASSED."));
					}
					else
					{
						Serial.print(F("GetFactor (8-bit inputs) tests FAILED. Errors: "));
						Serial.println(errorCount);
					}

					return errorCount == 0;
				}

				static inline bool TestGetFactorWideIntermediateRegression()
				{
					Serial.println(F("Starting GetFactor wide-intermediate regression tests..."));

					bool pass = true;

					const uint8_t unsignedNumerators[] = { 1u, 3u, 7u, 15u, 31u, 63u, 127u, 255u };
					const uint8_t unsignedDenominators[] = { 1u, 2u, 3u, 5u, 7u, 11u, 127u, 255u };

					for (size_t n = 0; n < sizeof(unsignedNumerators) / sizeof(unsignedNumerators[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(unsignedDenominators) / sizeof(unsignedDenominators[0]); ++d)
						{
							const uint8_t numerator = unsignedNumerators[n];
							const uint8_t denominator = unsignedDenominators[d];
							if (numerator > denominator)
								continue;

							const Scale16::factor_t result16 = Scale16::GetFactor(numerator, denominator);
							const Scale16::factor_t ref16 = RefGetFactor16(numerator, denominator);
							const Scale32::factor_t result32 = Scale32::GetFactor(numerator, denominator);
							const Scale32::factor_t ref32 = RefGetFactor32(numerator, denominator);

							if (result16 != ref16 || result32 != ref32)
							{
								Serial.print(F("Unsigned GetFactor regression: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								if (result16 != ref16)
								{
									Serial.print(F(" s16="));
									Serial.print(result16);
									Serial.print(F(" ref16="));
									Serial.print(ref16);
								}
								if (result32 != ref32)
								{
									Serial.print(F(" s32="));
									Serial.print(result32);
									Serial.print(F(" ref32="));
									Serial.print(ref32);
								}
								Serial.println();
								pass = false;
							}
						}
					}

					const int8_t signedNumerators[] = { -1, 0, 1, 3, 7, 15, 31, 63, 127 };
					const int8_t signedDenominators[] = { -1, 0, 1, 2, 3, 5, 7, 63, 127 };

					for (size_t n = 0; n < sizeof(signedNumerators) / sizeof(signedNumerators[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(signedDenominators) / sizeof(signedDenominators[0]); ++d)
						{
							const int8_t numerator = signedNumerators[n];
							const int8_t denominator = signedDenominators[d];
							if (denominator > 0 && numerator > denominator)
								continue;

							const Scale16::factor_t result16 = Scale16::GetFactor(numerator, denominator);
							const Scale16::factor_t ref16 = RefGetFactor16Signed(numerator, denominator);
							const Scale32::factor_t result32 = Scale32::GetFactor(numerator, denominator);
							const Scale32::factor_t ref32 = RefGetFactor32Signed(numerator, denominator);

							if (result16 != ref16 || result32 != ref32)
							{
								Serial.print(F("Signed GetFactor regression: n="));
								Serial.print((int)numerator);
								Serial.print(F(" d="));
								Serial.print((int)denominator);
								if (result16 != ref16)
								{
									Serial.print(F(" s16="));
									Serial.print(result16);
									Serial.print(F(" ref16="));
									Serial.print(ref16);
								}
								if (result32 != ref32)
								{
									Serial.print(F(" s32="));
									Serial.print(result32);
									Serial.print(F(" ref32="));
									Serial.print(ref32);
								}
								Serial.println();
								pass = false;
							}
						}
					}

					if (pass)
					{
						Serial.println(F("GetFactor wide-intermediate regression tests PASSED."));
					}
					else
					{
						Serial.println(F("GetFactor wide-intermediate regression tests FAILED."));
					}

					return pass;
				}

				static inline bool TestGetFactorRuntimeUnsignedRegression()
				{
					Serial.println(F("Starting GetFactor runtime unsigned regression tests..."));
					bool pass = true;

					const uint16_t numerators16[] = { 0u, 1u, 3u, 7u, 15u, 31u, 63u, 127u, 255u, 256u, 1023u, 4095u, 16383u, 32767u };
					const uint16_t denominators16[] = { 1u, 2u, 3u, 5u, 7u, 11u, 127u, 255u, 256u, 1023u, 4095u, 16384u, 32768u, 65535u };

					for (size_t n = 0; n < sizeof(numerators16) / sizeof(numerators16[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(denominators16) / sizeof(denominators16[0]); ++d)
						{
							const uint16_t numerator = numerators16[n];
							const uint16_t denominator = denominators16[d];
							const Scale16::factor_t runtime = Factor::Runtime::GetFactor16(numerator, denominator);
							const Scale16::factor_t reference = Factor::Constexpr::GetFactor16(numerator, denominator);

							if (runtime != reference)
							{
								Serial.print(F("GetFactor Runtime16 mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" runtime="));
								Serial.print(runtime);
								Serial.print(F(" ref="));
								Serial.println(reference);
								pass = false;
							}
						}
					}

					const uint32_t numerators32[] = { 0u, 1u, 3u, 7u, 15u, 31u, 63u, 127u, 255u, 65535u, 65536u, 1048575u, 16777215u, 268435455u };
					const uint32_t denominators32[] = { 1u, 2u, 3u, 5u, 7u, 11u, 127u, 255u, 65535u, 65536u, 1048576u, 16777216u, 268435456u };

					for (size_t n = 0; n < sizeof(numerators32) / sizeof(numerators32[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(denominators32) / sizeof(denominators32[0]); ++d)
						{
							const uint32_t numerator = numerators32[n];
							const uint32_t denominator = denominators32[d];
							const Scale32::factor_t runtime = Factor::Runtime::GetFactor32(numerator, denominator);
							const Scale32::factor_t reference = Factor::Constexpr::GetFactor32(numerator, denominator);

							if (runtime != reference)
							{
								Serial.print(F("GetFactor Runtime32 mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" runtime="));
								Serial.print(runtime);
								Serial.print(F(" ref="));
								Serial.println(reference);
								pass = false;
							}
						}
					}

					if (pass)
					{
						Serial.println(F("GetFactor runtime unsigned regression tests PASSED."));
					}
					else
					{
						Serial.println(F("GetFactor runtime unsigned regression tests FAILED."));
					}

					return pass;
				}

				static inline bool TestFactorScaleApiConsistency()
				{
					Serial.println(F("Starting FactorScale API consistency tests..."));

					bool pass = true;
					const int16_t numerators[] = { -1, 0, 1, 3, 7, 15, 31, 63, 127, 255 };
					const int16_t denominators[] = { -1, 0, 1, 2, 3, 5, 7, 11, 63, 127, 255 };
					const int16_t values[] = { INT8_MIN, -64, -1, 0, 1, 64, INT8_MAX, 255 };

					for (size_t n = 0; n < sizeof(numerators) / sizeof(numerators[0]); ++n)
					{
						for (size_t d = 0; d < sizeof(denominators) / sizeof(denominators[0]); ++d)
						{
							const int16_t numerator = numerators[n];
							const int16_t denominator = denominators[d];
							const bool offScale = denominator > 0 && numerator > denominator;
							volatile int16_t runtimeNumerator = numerator;
							volatile int16_t runtimeDenominator = denominator;

							const Scale8::factor_t constexpr8 = Factor::Constexpr::GetFactor8(numerator, denominator);
							const Scale8::factor_t runtime8 = Factor::Runtime::GetFactor8(numerator, denominator);
							const Scale8::factor_t auto8 = Factor::GetFactor8<int16_t>(runtimeNumerator, runtimeDenominator);
							const Scale16::factor_t constexpr16 = Factor::Constexpr::GetFactor16(numerator, denominator);
							const Scale16::factor_t runtime16 = Factor::Runtime::GetFactor16(numerator, denominator);
							const Scale16::factor_t auto16 = Factor::GetFactor16<int16_t>(runtimeNumerator, runtimeDenominator);
							const Scale32::factor_t constexpr32 = Factor::Constexpr::GetFactor32(numerator, denominator);
							const Scale32::factor_t runtime32 = Factor::Runtime::GetFactor32(numerator, denominator);
							const Scale32::factor_t auto32 = Factor::GetFactor32<int16_t>(runtimeNumerator, runtimeDenominator);
							const Scale8::factor_t ref8 = numerator < 0 ? RefGetFactor8Signed(numerator, denominator) : RefGetFactor8((uint8_t)numerator, denominator > 0 ? (uint8_t)denominator : uint8_t(0));

							if (!offScale && constexpr8 != ref8)
							{
								Serial.print(F("Scale8 constexpr mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" constexpr="));
								Serial.print(constexpr8);
								Serial.print(F(" ref="));
								Serial.println(ref8);
								pass = false;
							}

							if (!offScale && runtime8 != ref8)
							{
								Serial.print(F("Scale8 runtime mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" runtime="));
								Serial.print(runtime8);
								Serial.print(F(" ref="));
								Serial.println(ref8);
								pass = false;
							}

							const Scale8::factor_t expectedAuto8 =
#if defined(__AVR__) || (INTPTR_MAX == INT32_MAX)
								runtime8;
#else
								constexpr8;
#endif

							if (auto8 != expectedAuto8)
							{
								Serial.print(F("Scale8 automatic API mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" auto="));
								Serial.print(auto8);
								Serial.print(F(" constexpr="));
								Serial.println(constexpr8);
								pass = false;
							}

							const Scale16::factor_t ref16 = RefGetFactor16Signed(numerator, denominator);

							const Scale16::factor_t expectedAuto16 =
#if defined(__AVR__)
								runtime16;
#else
								constexpr16;
#endif

							if ((!offScale && (constexpr16 != ref16 || runtime16 != ref16)) || auto16 != expectedAuto16)
							{
								Serial.print(F("Scale16 factor mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" constexpr="));
								Serial.print(constexpr16);
								Serial.print(F(" runtime="));
								Serial.print(runtime16);
								Serial.print(F(" auto="));
								Serial.print(auto16);
								Serial.print(F(" ref="));
								Serial.println(ref16);
								pass = false;
							}

							const Scale32::factor_t ref32 = RefGetFactor32Signed(numerator, denominator);

							const Scale32::factor_t expectedAuto32 =
#if (INTPTR_MAX == INT32_MAX)
								runtime32;
#else
								constexpr32;
#endif

							if ((!offScale && (constexpr32 != ref32 || runtime32 != ref32)) || auto32 != expectedAuto32)
							{
								Serial.print(F("Scale32 factor mismatch: n="));
								Serial.print(numerator);
								Serial.print(F(" d="));
								Serial.print(denominator);
								Serial.print(F(" constexpr="));
								Serial.print(constexpr32);
								Serial.print(F(" runtime="));
								Serial.print(runtime32);
								Serial.print(F(" auto="));
								Serial.print(auto32);
								Serial.print(F(" ref="));
								Serial.println(ref32);
								pass = false;
							}
						}
					}

					const Scale8::factor_t scale8 = Scale8::SCALE_1X;
					const Scale16::factor_t scale16 = Scale16::SCALE_1X;
					const Scale32::factor_t scale32 = Scale32::SCALE_1X;

					for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
					{
						const int16_t value = values[i];

						const int16_t constexprScale8 = ScaleAliases::Constexpr::Scale(scale8, value);
						const int16_t runtimeScale8 = ScaleAliases::Runtime::Scale(scale8, value);
						const int16_t autoScale8 = ScaleAliases::Scale(scale8, value);
						const int16_t refScale8 = RefScale8((int16_t)value, scale8);

						if (constexprScale8 != refScale8 || runtimeScale8 != refScale8 || autoScale8 != constexprScale8)
						{
							Serial.print(F("Scale8 apply mismatch: value="));
							Serial.print(value);
							Serial.print(F(" constexpr="));
							Serial.print(constexprScale8);
							Serial.print(F(" runtime="));
							Serial.print(runtimeScale8);
							Serial.print(F(" auto="));
							Serial.print(autoScale8);
							Serial.print(F(" ref="));
							Serial.println(refScale8);
							pass = false;
						}

						const int16_t constexprScale16 = ScaleAliases::Constexpr::Scale(scale16, value);
						const int16_t runtimeScale16 = ScaleAliases::Runtime::Scale(scale16, value);
						const int16_t autoScale16 = ScaleAliases::Scale(scale16, value);
						const int16_t refScale16 = RefScale16((int16_t)value, scale16);

						if (constexprScale16 != refScale16 || runtimeScale16 != refScale16 || autoScale16 != constexprScale16)
						{
							Serial.print(F("Scale16 apply mismatch: value="));
							Serial.print(value);
							Serial.print(F(" constexpr="));
							Serial.print(constexprScale16);
							Serial.print(F(" runtime="));
							Serial.print(runtimeScale16);
							Serial.print(F(" auto="));
							Serial.print(autoScale16);
							Serial.print(F(" ref="));
							Serial.println(refScale16);
							pass = false;
						}

						const int32_t value32 = value;
						const int32_t constexprScale32 = ScaleAliases::Constexpr::Scale(scale32, value32);
						const int32_t runtimeScale32 = ScaleAliases::Runtime::Scale(scale32, value32);
						const int32_t autoScale32 = ScaleAliases::Scale(scale32, value32);
						const int32_t refScale32 = RefScale32(value32, scale32);

						if (constexprScale32 != refScale32 || runtimeScale32 != refScale32 || autoScale32 != constexprScale32)
						{
							Serial.print(F("Scale32 apply mismatch: value="));
							Serial.print(value32);
							Serial.print(F(" constexpr="));
							Serial.print(constexprScale32);
							Serial.print(F(" runtime="));
							Serial.print(runtimeScale32);
							Serial.print(F(" auto="));
							Serial.print(autoScale32);
							Serial.print(F(" ref="));
							Serial.println(refScale32);
							pass = false;
						}
					}

					if (pass)
					{
						Serial.println(F("FactorScale API consistency tests PASSED."));
					}
					else
					{
						Serial.println(F("FactorScale API consistency tests FAILED."));
					}

					return pass;
				}

				template<uint32_t MaxIterations = 50000>
				static inline bool RunTests()
				{
					bool pass = true;

					pass &= TestSignedUnsignedVariants();
					pass &= TestFactorScaleApiConsistency();
					pass &= TestGetFactorExhaustive8();
					pass &= TestGetFactorWideIntermediateRegression();
					pass &= TestGetFactorRuntimeUnsignedRegression();

					pass &= TestScale8Exhaustive8();
					pass &= TestScale16Exhaustive8();

					pass &= TestScale8SignedValues();
					pass &= TestScale16SignedSample();

					pass &= TestScale8Sample<MaxIterations>();
					pass &= TestScale16Sample<MaxIterations / 10>();

					// New: Scale32 coverage and signed GetFactor coverage
					pass &= TestScale32Sample<1000>();
					pass &= TestScale32GetFactor();
					pass &= TestScale32EdgeCases();
					pass &= TestScale8GetFactorSigned();
					pass &= TestScale16GetFactorSigned();

					if (!pass)
					{
						Serial.println(F("FixedPoint::Scale tests FAILED."));
					}

					return pass;
				}

				static inline bool RunExhaustive()
				{
					bool pass = true;
					pass &= TestSignedFactorScaleSampleMatrix();
					pass &= TestSignedFactorScale8Exhaustive();
					pass &= TestSignedGetFactor8Exhaustive();
					pass &= TestSignedGetFactorWideInputRegression();
					pass &= TestSignedFactorScale16Exhaustive8();
					pass &= TestSignedGetFactor16Exhaustive8();
					return pass;
				}
			}
		}
	}
}
#endif