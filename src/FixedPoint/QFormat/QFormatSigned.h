#ifndef _INTEGER_SIGNAL_Q_FORMAT_SIGNED_h
#define _INTEGER_SIGNAL_Q_FORMAT_SIGNED_h

#include <stdint.h>
#include "Base/Operation.h"
#include "Base/TypeTraits.h"
#include "Base/BitSize.h"
#include "Base/BitShift.h"
#include "ScalarRatio.h"

namespace IntegerSignal
{
	namespace QFormatSigned
	{
		using namespace TypeTraits::TypeLimits;
		using namespace TypeTraits::TypeNext;
		using namespace TypeTraits::TypeConditional;
		using namespace BitSize;

		/// <summary>
		/// Signed Q-format fixed-point value.
		/// Provides scaling, interpolation, and arithmetic for signed fixed-point math.
		/// 
		/// Format restriction:</b> The Q-format scalar is always a power-of-2 value, specifically (max_value >> 1) for the underlying type.
		/// This means only certain fractional ranges are representable, and the scaling is not fully general.
		/// 
		/// Performance: This restriction enables all scaling and interpolation operations to use fast bit-shifting instead of division or floating-point math.
		/// As a result, all arithmetic is highly efficient and suitable for real-time and embedded applications.
		/// </summary>
		/// <typeparam name="signed_scalar_t">Underlying signed integer type.</typeparam>
		template<typename signed_scalar_t>
		class TemplateFormat
		{
		public:
			/// <summary>
			/// Underlying signed integer type.
			/// </summary>
			using scalar_t = signed_scalar_t;

		public:
			/// <summary>
			/// Maximum positive scalar value for unit in the Q-format.
			/// </summary>
			static constexpr scalar_t SCALAR_UNIT = SignedRightShift(type_limits<scalar_t>::Max(), 1) + 1;

			/// <summary>
			/// Maximum negative scalar value for unit in the Q-format.
			/// </summary>
			static constexpr scalar_t SCALAR_UNIT_NEGATIVE = -SCALAR_UNIT;

		private:
			/// <summary>
			/// Number of bits to shift for scaling operations.
			/// </summary>
			static constexpr uint8_t BIT_SHIFTS = bit_count<SCALAR_UNIT>::value - 1;

			// Compile-time validation.
			static_assert((SCALAR_UNIT& (SCALAR_UNIT - 1)) == 0,
				"TemplateSignedQFormat: SCALAR_UNIT must be a power of two.");
			static_assert(BIT_SHIFTS == IntegerSignal::GetBitShifts(static_cast<int64_t>(SCALAR_UNIT)),
				"TemplateSignedQFormat: BIT_SHIFTS must equal log2(SCALAR_UNIT).");

		public:
			/// <summary>
			/// Checks if a scalar value is valid.
			/// </summary>
			static constexpr bool Valid(const scalar_t scalarValue)
			{
				return scalarValue >= SCALAR_UNIT_NEGATIVE && scalarValue <= SCALAR_UNIT;
			}

			/// <summary>
			/// Calculates a Q-format scalar from a ratio, without validation or clamping.
			/// Requires a nonzero denominator and a ratio in [-1; +1].
			/// The scaled numerator must fit the signed intermediate type.
			/// </summary>
			template<typename ArgT>
			static constexpr scalar_t GetScalar(const ArgT numerator, const ArgT denominator)
			{
				using wider_value_t = typename larger_type<ArgT, scalar_t>::type;
				using intermediate_t = typename next_int_type<wider_value_t>::type;

				return static_cast<scalar_t>((static_cast<intermediate_t>(numerator) * SCALAR_UNIT) / static_cast<intermediate_t>(denominator));
			}

			/// <summary>
			/// Fractions a value by a given Q-format scalar.
			/// </summary>
			template<typename T>
			inline static constexpr T Fraction(const scalar_t scalarValue, const T value)
			{
				using larger_t = typename larger_type<T, scalar_t>::type;
				using intermediate_t = typename next_int_type<larger_t>::type;

				return static_cast<T>(SignedRightShift(static_cast<intermediate_t>(value) * scalarValue, BIT_SHIFTS));
			}
		};

		namespace Scalar
		{
			namespace Implementation
			{
				/// <summary>
				/// Q-format owns signed scalar-generation dispatch, including the fixed-width constexpr, runtime, and policy-selected entry points.
				/// Public facades such as FixedPoint::ScalarFraction forward here so behavior and explicit path selection remain centralized.
				/// </summary>
				namespace Constexpr
				{
					template<typename T>
					static constexpr int8_t GetScalarS8(const T numerator, const T denominator)
					{
						return TemplateFormat<int8_t>::GetScalar(numerator, denominator);
					}

					template<typename T>
					static constexpr int16_t GetScalarS16(const T numerator, const T denominator)
					{
						return TemplateFormat<int16_t>::GetScalar(numerator, denominator);
					}

					template<typename T>
					static constexpr int32_t GetScalarS32(const T numerator, const T denominator)
					{
						return TemplateFormat<int32_t>::GetScalar(numerator, denominator);
					}
				}

				/// <summary>
				/// Runtime-only implementation of GetScalar for signed types, optimized for platforms without fast division or where the denominator is small.
				/// </summary>
				namespace Runtime
				{
					inline int8_t GetScalarS8(const int8_t numerator, const int8_t denominator)
					{
#if defined(INTEGER_SIGNAL_DISABLE_ACCELERATION)
						return Constexpr::GetScalarS8(numerator, denominator);
#else
						const uint8_t sign = static_cast<uint8_t>(numerator) ^ static_cast<uint8_t>(denominator);
						const bool negative = (sign & 0x80) != 0;
						// Magnitudes are at most 128, so doubling a proper remainder fits in a byte.
						uint8_t remainder = numerator < 0 ? static_cast<uint8_t>(-int16_t(numerator)) : static_cast<uint8_t>(numerator);
						const uint8_t magnitudeDenominator = denominator < 0 ? static_cast<uint8_t>(-int16_t(denominator)) : static_cast<uint8_t>(denominator);
						if (remainder == magnitudeDenominator)
							return negative ? TemplateFormat<int8_t>::SCALAR_UNIT_NEGATIVE : TemplateFormat<int8_t>::SCALAR_UNIT;

						uint8_t scalar = 0;

						remainder <<= 1;
						if (remainder >= magnitudeDenominator)
						{
							remainder -= magnitudeDenominator;
							scalar |= 0x20;
						}

						remainder <<= 1;
						if (remainder >= magnitudeDenominator)
						{
							remainder -= magnitudeDenominator;
							scalar |= 0x10;
						}

						remainder <<= 1;
						if (remainder >= magnitudeDenominator)
						{
							remainder -= magnitudeDenominator;
							scalar |= 0x08;
						}

						remainder <<= 1;
						if (remainder >= magnitudeDenominator)
						{
							remainder -= magnitudeDenominator;
							scalar |= 0x04;
						}

						remainder <<= 1;
						if (remainder >= magnitudeDenominator)
						{
							remainder -= magnitudeDenominator;
							scalar |= 0x02;
						}

						remainder <<= 1;
						if (remainder >= magnitudeDenominator)
						{
							scalar |= 0x01;
						}

						return negative ? -static_cast<int8_t>(scalar) : static_cast<int8_t>(scalar);
#endif
					}

					template<typename T>
					inline int8_t GetScalarS8(const T numerator, const T denominator)
					{
#if defined(INTEGER_SIGNAL_DISABLE_ACCELERATION)
						return Constexpr::GetScalarS8(numerator, denominator);
#else
						return sizeof(T) == sizeof(int8_t) && TypeTraits::TypeSign::is_signed<T>::value
							? GetScalarS8(static_cast<int8_t>(numerator), static_cast<int8_t>(denominator))
							: FixedPoint::Detail::ScalarRatio::Signed(numerator, denominator, TemplateFormat<int8_t>::SCALAR_UNIT);
#endif
					}

					inline int16_t GetScalarS16(const int16_t numerator, const int16_t denominator)
					{
#if defined(INTEGER_SIGNAL_DISABLE_ACCELERATION)
						return Constexpr::GetScalarS16(numerator, denominator);
#else
						const uint16_t sign = static_cast<uint16_t>(numerator) ^ static_cast<uint16_t>(denominator);
						const bool negative = (sign & 0x8000) != 0;
						// Magnitudes are at most 32768, so doubling a proper remainder fits in 16 bits.
						uint16_t remainder = numerator < 0 ? static_cast<uint16_t>(-int32_t(numerator)) : static_cast<uint16_t>(numerator);
						const uint16_t magnitudeDenominator = denominator < 0 ? static_cast<uint16_t>(-int32_t(denominator)) : static_cast<uint16_t>(denominator);
						if (remainder == magnitudeDenominator)
							return negative ? TemplateFormat<int16_t>::SCALAR_UNIT_NEGATIVE : TemplateFormat<int16_t>::SCALAR_UNIT;
						int16_t scalar = 0;

						for (int16_t bit = TemplateFormat<int16_t>::SCALAR_UNIT >> 1; bit != 0; bit >>= 1)
						{
							remainder <<= 1;
							if (remainder >= magnitudeDenominator)
							{
								remainder -= magnitudeDenominator;
								scalar |= bit;
							}
						}

						return negative ? -scalar : scalar;
#endif
					}

					template<typename T>
					inline int16_t GetScalarS16(const T numerator, const T denominator)
					{
#if defined(INTEGER_SIGNAL_DISABLE_ACCELERATION)
						return Constexpr::GetScalarS16(numerator, denominator);
#else
						return sizeof(T) < sizeof(int16_t) || (sizeof(T) == sizeof(int16_t) && TypeTraits::TypeSign::is_signed<T>::value)
							? GetScalarS16(static_cast<int16_t>(numerator), static_cast<int16_t>(denominator))
							: FixedPoint::Detail::ScalarRatio::Signed(numerator, denominator, TemplateFormat<int16_t>::SCALAR_UNIT);
#endif
					}

					template<typename T>
					inline int32_t GetScalarS32(const T numerator, const T denominator)
					{
#if defined(INTEGER_SIGNAL_DISABLE_ACCELERATION)
						return Constexpr::GetScalarS32(numerator, denominator);
#else
						return FixedPoint::Detail::ScalarRatio::Signed(numerator, denominator, TemplateFormat<int32_t>::SCALAR_UNIT);
#endif
					}
				}

				/// <summary>
				/// Policy-based selection of the appropriate GetScalar implementation for signed types.
				/// Chooses between runtime-optimized and constexpr implementations based on platform and configuration.
				/// AVR uses the runtime implementation for all scalar widths.
				/// Other 32-bit platforms use runtime unless ARM hardware division is available.
				/// </summary>
				namespace Policy
				{
					template<typename T>
					inline int8_t GetScalarS8(const T numerator, const T denominator)
					{
#if defined(__AVR__)
						return Runtime::GetScalarS8(numerator, denominator);
#else
						return Constexpr::GetScalarS8(numerator, denominator);
#endif
					}

					template<typename T>
					inline int16_t GetScalarS16(const T numerator, const T denominator)
					{
#if defined(__AVR__)
						return Runtime::GetScalarS16(numerator, denominator);
#else
						return Constexpr::GetScalarS16(numerator, denominator);
#endif
					}

					template<typename T>
					inline int32_t GetScalarS32(const T numerator, const T denominator)
					{
#if defined(__AVR__) || ((INTPTR_MAX == INT32_MAX) && !defined(__ARM_FEATURE_IDIV) && !defined(__ARM_ARCH_EXT_IDIV__))
						return Runtime::GetScalarS32(numerator, denominator);
#else
						return Constexpr::GetScalarS32(numerator, denominator);
#endif
					}
				}

				template<typename T>
				static constexpr int8_t GetScalarS8Constexpr(const T numerator, const T denominator)
				{
					return TemplateFormat<int8_t>::GetScalar(numerator, denominator);
				}

				template<typename T>
				static constexpr int16_t GetScalarS16Constexpr(const T numerator, const T denominator)
				{
					return TemplateFormat<int16_t>::GetScalar(numerator, denominator);
				}

				template<typename T>
				static constexpr int32_t GetScalarS32Constexpr(const T numerator, const T denominator)
				{
					return TemplateFormat<int32_t>::GetScalar(numerator, denominator);
				}

				template<typename T>
				static inline int8_t GetScalarS8Runtime(const T numerator, const T denominator)
				{
					return Runtime::GetScalarS8(numerator, denominator);
				}

				template<typename T>
				static inline int16_t GetScalarS16Runtime(const T numerator, const T denominator)
				{
					return Runtime::GetScalarS16(numerator, denominator);
				}

				template<typename T>
				static inline int32_t GetScalarS32Runtime(const T numerator, const T denominator)
				{
					return Runtime::GetScalarS32(numerator, denominator);
				}

				template<typename T>
				static inline int8_t GetScalarS8(const T numerator, const T denominator)
				{
					return Policy::GetScalarS8(numerator, denominator);
				}

				template<typename T>
				static inline int16_t GetScalarS16(const T numerator, const T denominator)
				{
					return Policy::GetScalarS16(numerator, denominator);
				}

				template<typename T>
				static inline int32_t GetScalarS32(const T numerator, const T denominator)
				{
					return Policy::GetScalarS32(numerator, denominator);
				}
			}

			/// <summary>
			/// Explicit runtime-optimized versions of GetScalar for specific types and platforms.
			/// Q-format owns these entry points; higher-level fixed-point facades only forward to them.
			/// </summary>
			namespace Runtime
			{
				template<typename T>
				inline int8_t GetScalarS8(const T numerator, const T denominator)
				{
					return Implementation::Runtime::GetScalarS8(numerator, denominator);
				}

				template<typename T>
				inline int8_t GetScalarS8Explicit(const T numerator, const T denominator)
				{
					return Implementation::GetScalarS8Runtime(numerator, denominator);
				}

				template<typename T>
				inline int16_t GetScalarS16(const T numerator, const T denominator)
				{
					return Implementation::Runtime::GetScalarS16(numerator, denominator);
				}

				template<typename T>
				inline int16_t GetScalarS16Explicit(const T numerator, const T denominator)
				{
					return Implementation::GetScalarS16Runtime(numerator, denominator);
				}

				template<typename T>
				inline int32_t GetScalarS32(const T numerator, const T denominator)
				{
					return Implementation::Runtime::GetScalarS32(numerator, denominator);
				}

				template<typename T>
				inline int32_t GetScalarS32Explicit(const T numerator, const T denominator)
				{
					return Implementation::GetScalarS32Runtime(numerator, denominator);
				}
			}

			/// <summary>
			/// Explicit constexpr versions of GetScalar for compile-time evaluation.
			/// Q-format owns these entry points; higher-level fixed-point facades only forward to them.
			/// </summary>
			namespace Constexpr
			{
				template<typename T>
				static constexpr int8_t GetScalarS8(const T numerator, const T denominator)
				{
					return Implementation::Constexpr::GetScalarS8(numerator, denominator);
				}

				template<typename T>
				static constexpr int8_t GetScalarS8Explicit(const T numerator, const T denominator)
				{
					return Implementation::GetScalarS8Constexpr(numerator, denominator);
				}

				template<typename T>
				static constexpr int16_t GetScalarS16(const T numerator, const T denominator)
				{
					return Implementation::Constexpr::GetScalarS16(numerator, denominator);
				}

				template<typename T>
				static constexpr int16_t GetScalarS16Explicit(const T numerator, const T denominator)
				{
					return Implementation::GetScalarS16Constexpr(numerator, denominator);
				}

				template<typename T>
				static constexpr int32_t GetScalarS32(const T numerator, const T denominator)
				{
					return Implementation::Constexpr::GetScalarS32(numerator, denominator);
				}

				template<typename T>
				static constexpr int32_t GetScalarS32Explicit(const T numerator, const T denominator)
				{
					return Implementation::GetScalarS32Constexpr(numerator, denominator);
				}
			}

			template<typename T>
			inline int8_t GetScalarS8(const T numerator, const T denominator)
			{
				return Implementation::Policy::GetScalarS8(numerator, denominator);
			}

			template<typename T>
			inline int8_t GetScalarS8Explicit(const T numerator, const T denominator)
			{
				return Implementation::GetScalarS8(numerator, denominator);
			}

			template<typename T>
			inline int16_t GetScalarS16(const T numerator, const T denominator)
			{
				return Implementation::Policy::GetScalarS16(numerator, denominator);
			}

			template<typename T>
			inline int16_t GetScalarS16Explicit(const T numerator, const T denominator)
			{
				return Implementation::GetScalarS16(numerator, denominator);
			}

			template<typename T>
			inline int32_t GetScalarS32(const T numerator, const T denominator)
			{
				return Implementation::Policy::GetScalarS32(numerator, denominator);
			}

			template<typename T>
			inline int32_t GetScalarS32Explicit(const T numerator, const T denominator)
			{
				return Implementation::GetScalarS32(numerator, denominator);
			}
		}
	}
}

#endif