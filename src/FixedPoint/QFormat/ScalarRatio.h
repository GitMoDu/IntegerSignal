#ifndef _INTEGER_SIGNAL_Q_FORMAT_SCALAR_RATIO_h
#define _INTEGER_SIGNAL_Q_FORMAT_SCALAR_RATIO_h

#include <stdint.h>
#include "Base/TypeTraits.h"
#include "Base/Operation.h"

namespace IntegerSignal
{
	namespace FixedPoint
	{
		namespace Detail
		{
			namespace ScalarRatio
			{
						// The remainder stays below the denominator; unsigned wrap preserves the
						// low bits when doubling it crosses the type's highest bit.
						template<typename Result, typename Remainder>
						inline Result Fraction(Remainder remainder, const Remainder denominator, const Result unit)
						{
							Result scalar = 0;
		#if defined(__AVR__)
							// AVR benchmarks favor a shifting mask for Q0.30, but an accumulator for UQ0.31.
							if (sizeof(Result) == sizeof(int32_t) && TypeTraits::TypeSign::is_signed<Result>::value)
							{
								for (Result bit = unit >> 1; bit != 0; bit >>= 1)
								{
									const bool carry = (remainder >> (sizeof(Remainder) * 8 - 1)) != 0;
									remainder = static_cast<Remainder>(remainder << 1);
									if (carry || remainder >= denominator)
									{
										remainder = static_cast<Remainder>(remainder - denominator);
										scalar |= bit;
									}
								}
								return scalar;
							}
		#endif
							for (uint8_t bits = GetBitShifts(unit); bits != 0; --bits)
							{
								scalar = static_cast<Result>(scalar << 1);
								const bool carry = (remainder >> (sizeof(Remainder) * 8 - 1)) != 0;
								remainder = static_cast<Remainder>(remainder << 1);
								if (carry || remainder >= denominator)
								{
									remainder = static_cast<Remainder>(remainder - denominator);
									scalar |= 1;
								}
							}
							return scalar;
						}

						template<typename Result, typename T>
						inline Result Unsigned(const T numerator, const T denominator, const Result unit)
						{
							if (numerator == denominator)
								return unit;
							using unsigned_t = typename TypeTraits::TypeSign::make_unsigned<T>::type;
		#if defined(__AVR__)
							if (sizeof(unsigned_t) > sizeof(uint16_t) && static_cast<unsigned_t>(denominator) <= UINT16_MAX)
								return Fraction<Result>(static_cast<uint16_t>(numerator), static_cast<uint16_t>(denominator), unit);
		#endif
							return Fraction<Result>(static_cast<unsigned_t>(numerator), static_cast<unsigned_t>(denominator), unit);
						}

						template<typename Result, typename T>
						inline Result Signed(const T numerator, const T denominator, const Result unit)
						{
							using unsigned_t = typename TypeTraits::TypeSign::make_unsigned<T>::type;
							const bool negative = (numerator < 0) != (denominator < 0);
							const unsigned_t n = numerator < 0 ? static_cast<unsigned_t>(unsigned_t(0) - static_cast<unsigned_t>(numerator)) : static_cast<unsigned_t>(numerator);
							const unsigned_t d = denominator < 0 ? static_cast<unsigned_t>(unsigned_t(0) - static_cast<unsigned_t>(denominator)) : static_cast<unsigned_t>(denominator);
							if (n == d)
								return negative ? -unit : unit;
		#if defined(__AVR__)
							if (sizeof(unsigned_t) > sizeof(uint16_t) && d <= UINT16_MAX)
							{
								const Result magnitude = Fraction<Result>(static_cast<uint16_t>(n), static_cast<uint16_t>(d), unit);
								return negative ? -magnitude : magnitude;
							}
		#endif
							const Result magnitude = Fraction<Result>(n, d, unit);
							return negative ? -magnitude : magnitude;
						}
			}
		}
	}
}

#endif
