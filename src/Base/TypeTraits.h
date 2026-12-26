#ifndef _INTEGER_SIGNAL_TYPE_TRAITS_h
#define _INTEGER_SIGNAL_TYPE_TRAITS_h

#include <stddef.h>
#include <stdint.h>

namespace IntegerSignal
{
	/// <summary>
	/// Provides type traits and utilities for integer types.
	/// Organized into namespaces for limits, type promotion, tag dispatch, and signed/unsigned detection.
	/// Used throughout IntegerSignal for safe, efficient fixed-point and signal processing.
	/// </summary>
	namespace TypeTraits
	{
		namespace TypeLimits
		{
			namespace Implementation
			{
				template<typename T, size_t Size, bool IsUnsigned>
				struct type_limits_by_size;

				template<typename T> struct type_limits_by_size<T, 1, true> { static constexpr T Max() { return static_cast<T>(UINT8_MAX); }  static constexpr T Min() { return 0; } };
				template<typename T> struct type_limits_by_size<T, 2, true> { static constexpr T Max() { return static_cast<T>(UINT16_MAX); } static constexpr T Min() { return 0; } };
				template<typename T> struct type_limits_by_size<T, 4, true> { static constexpr T Max() { return static_cast<T>(UINT32_MAX); } static constexpr T Min() { return 0; } };
				template<typename T> struct type_limits_by_size<T, 8, true> { static constexpr T Max() { return static_cast<T>(UINT64_MAX); } static constexpr T Min() { return 0; } };

				template<typename T> struct type_limits_by_size<T, 1, false> { static constexpr T Max() { return static_cast<T>(INT8_MAX); }  static constexpr T Min() { return static_cast<T>(INT8_MIN); } };
				template<typename T> struct type_limits_by_size<T, 2, false> { static constexpr T Max() { return static_cast<T>(INT16_MAX); } static constexpr T Min() { return static_cast<T>(INT16_MIN); } };
				template<typename T> struct type_limits_by_size<T, 4, false> { static constexpr T Max() { return static_cast<T>(INT32_MAX); } static constexpr T Min() { return static_cast<T>(INT32_MIN); } };
				template<typename T> struct type_limits_by_size<T, 8, false> { static constexpr T Max() { return static_cast<T>(INT64_MAX); } static constexpr T Min() { return static_cast<T>(INT64_MIN); } };
			}

			/// <summary>
			/// Returns min/max values for supported integer types.
			/// Specializes all standard fundamental signed/unsigned integer types so fixed-width typedefs
			/// (uint8_t..int64_t) and distinct fundamental types (e.g. int vs int32_t on ARM) all work.
			/// </summary>
			template<typename T>
			struct type_limits;

			// Specializations for unsigned fundamental integer types
			template<> struct type_limits<unsigned char> : Implementation::type_limits_by_size<unsigned char, sizeof(unsigned char), true> {};
			template<> struct type_limits<unsigned short> : Implementation::type_limits_by_size<unsigned short, sizeof(unsigned short), true> {};
			template<> struct type_limits<unsigned int> : Implementation::type_limits_by_size<unsigned int, sizeof(unsigned int), true> {};
			template<> struct type_limits<unsigned long> : Implementation::type_limits_by_size<unsigned long, sizeof(unsigned long), true> {};
			template<> struct type_limits<unsigned long long> : Implementation::type_limits_by_size<unsigned long long, sizeof(unsigned long long), true> {};

			// Specializations for signed fundamental integer types
			template<> struct type_limits<signed char> : Implementation::type_limits_by_size<signed char, sizeof(signed char), false> {};
			template<> struct type_limits<short> : Implementation::type_limits_by_size<short, sizeof(short), false> {};
			template<> struct type_limits<int> : Implementation::type_limits_by_size<int, sizeof(int), false> {};
			template<> struct type_limits<long> : Implementation::type_limits_by_size<long, sizeof(long), false> {};
			template<> struct type_limits<long long> : Implementation::type_limits_by_size<long long, sizeof(long long), false> {};
		}

		namespace TypeNext
		{
			namespace Implementation
			{
				template<size_t Size> struct next_uint_by_size;
				template<> struct next_uint_by_size<1> { using type = uint16_t; };
				template<> struct next_uint_by_size<2> { using type = uint32_t; };
				template<> struct next_uint_by_size<4> { using type = uint64_t; };
				template<> struct next_uint_by_size<8> { using type = uint64_t; };

				template<size_t Size> struct next_int_by_size;
				template<> struct next_int_by_size<1> { using type = int16_t; };
				template<> struct next_int_by_size<2> { using type = int32_t; };
				template<> struct next_int_by_size<4> { using type = int64_t; };
				template<> struct next_int_by_size<8> { using type = int64_t; };
			}

			/// <summary>
			/// Promotes an integer type to the next larger unsigned type.
			/// Used for intermediate calculations to prevent overflow.
			/// </summary>
			template<typename T> struct next_uint_type;
			template<> struct next_uint_type<unsigned char> { using type = typename Implementation::next_uint_by_size<sizeof(unsigned char)>::type; };
			template<> struct next_uint_type<unsigned short> { using type = typename Implementation::next_uint_by_size<sizeof(unsigned short)>::type; };
			template<> struct next_uint_type<unsigned int> { using type = typename Implementation::next_uint_by_size<sizeof(unsigned int)>::type; };
			template<> struct next_uint_type<unsigned long> { using type = typename Implementation::next_uint_by_size<sizeof(unsigned long)>::type; };
			template<> struct next_uint_type<unsigned long long> { using type = typename Implementation::next_uint_by_size<sizeof(unsigned long long)>::type; };
			template<> struct next_uint_type<signed char> { using type = typename Implementation::next_uint_by_size<sizeof(signed char)>::type; };
			template<> struct next_uint_type<short> { using type = typename Implementation::next_uint_by_size<sizeof(short)>::type; };
			template<> struct next_uint_type<int> { using type = typename Implementation::next_uint_by_size<sizeof(int)>::type; };
			template<> struct next_uint_type<long> { using type = typename Implementation::next_uint_by_size<sizeof(long)>::type; };
			template<> struct next_uint_type<long long> { using type = typename Implementation::next_uint_by_size<sizeof(long long)>::type; };

			/// <summary>
			/// Promotes an integer type to the next larger signed type.
			/// Used for intermediate calculations to prevent overflow.
			/// </summary>
			template<typename T> struct next_int_type;
			template<> struct next_int_type<unsigned char> { using type = typename Implementation::next_int_by_size<sizeof(unsigned char)>::type; };
			template<> struct next_int_type<unsigned short> { using type = typename Implementation::next_int_by_size<sizeof(unsigned short)>::type; };
			template<> struct next_int_type<unsigned int> { using type = typename Implementation::next_int_by_size<sizeof(unsigned int)>::type; };
			template<> struct next_int_type<unsigned long> { using type = typename Implementation::next_int_by_size<sizeof(unsigned long)>::type; };
			template<> struct next_int_type<unsigned long long> { using type = typename Implementation::next_int_by_size<sizeof(unsigned long long)>::type; };
			template<> struct next_int_type<signed char> { using type = typename Implementation::next_int_by_size<sizeof(signed char)>::type; };
			template<> struct next_int_type<short> { using type = typename Implementation::next_int_by_size<sizeof(short)>::type; };
			template<> struct next_int_type<int> { using type = typename Implementation::next_int_by_size<sizeof(int)>::type; };
			template<> struct next_int_type<long> { using type = typename Implementation::next_int_by_size<sizeof(long)>::type; };
			template<> struct next_int_type<long long> { using type = typename Implementation::next_int_by_size<sizeof(long long)>::type; };
		}

		/// <summary>
		/// Tag type for true/false value in type traits.
		/// Used for tag dispatch in template metaprogramming.
		/// </summary>
		namespace TypeDispatch
		{
			struct TrueType {};
			struct FalseType {};

			// std::is_same equivalent (C++11, no <type_traits> dependency).
			template<typename T, typename U>
			struct is_same { enum { value = false }; using type = FalseType; };

			template<typename T>
			struct is_same<T, T> { enum { value = true }; using type = TrueType; };
		}

		namespace TypeProperties
		{
			/// <summary>
			/// Type trait to detect whether a type is trivially copyable without depending on the standard library.
			/// is_supported is false when the compiler does not expose the required intrinsic.
			/// </summary>
#if defined(_MSC_VER) || (defined(__GNUC__) && (__GNUC__ >= 5))
			template<typename T>
			struct is_trivially_copyable { enum { value = __is_trivially_copyable(T), is_supported = true }; };
#elif defined(__has_builtin)
#if __has_builtin(__is_trivially_copyable)
			template<typename T>
			struct is_trivially_copyable { enum { value = __is_trivially_copyable(T), is_supported = true }; };
#else
			template<typename T>
			struct is_trivially_copyable { enum { value = false, is_supported = false }; };
#endif
#else
			template<typename T>
			struct is_trivially_copyable { enum { value = false, is_supported = false }; };
#endif
		}

		/// <summary>
		/// Provides type traits for a conditional type selector.
		/// </summary>
		namespace TypeConditional
		{
			template<typename T1, typename T2, bool use_first>
			struct conditional_type { using type = T1; };
			template<typename T1, typename T2>
			struct conditional_type<T1, T2, false> { using type = T2; };

			template<typename T1, typename T2>
			struct larger_type {
				enum { value = (sizeof(T1) >= sizeof(T2)) };
				using type = typename conditional_type<T1, T2, value>::type;
			};

			template<typename T1, typename T2>
			struct smaller_type {
				enum { value = (sizeof(T1) < sizeof(T2)) };
				using type = typename conditional_type<T1, T2, value>::type;
			};
		}

		/// <summary>
		/// Provides enable_if/disable_if SFINAE helpers.
		/// </summary>
		namespace TypeEnableIf
		{
			template<bool Condition, typename T = void>
			struct enable_if {};

			template<typename T>
			struct enable_if<true, T> { using type = T; };

			template<bool Condition, typename T = void>
			struct disable_if { using type = T; };

			template<typename T>
			struct disable_if<true, T> {};
		}

		namespace TypeEvaluation
		{
			using ConstantEvaluatedType = TypeDispatch::TrueType;
			using RuntimeEvaluatedType = TypeDispatch::FalseType;

			template<bool IsConstant>
			struct evaluation_tag { using type = RuntimeEvaluatedType; };

			template<>
			struct evaluation_tag<true> { using type = ConstantEvaluatedType; };

#if defined(__cpp_if_consteval) \
	|| (defined(_MSC_VER) && (_MSC_VER >= 1925)) \
	|| (defined(__GNUC__) && (__GNUC__ >= 9))
#define INTEGER_SIGNAL_HAS_IS_CONSTANT_EVALUATED 1
#elif defined(__has_builtin)
#if __has_builtin(__builtin_is_constant_evaluated)
#define INTEGER_SIGNAL_HAS_IS_CONSTANT_EVALUATED 1
#else
#define INTEGER_SIGNAL_HAS_IS_CONSTANT_EVALUATED 0
#endif
#else
#define INTEGER_SIGNAL_HAS_IS_CONSTANT_EVALUATED 0
#endif

			/// <summary>
			/// Detects whether the current evaluation context is a constant-evaluated expression.
			/// Uses the strongest compiler feature available and falls back to false when unsupported.
			/// 
			/// Intended targets include Arduino boards, such as Uno 328P (AVR), 
			/// STM32 (ARM Cortex-M), RP2040/RP2350 (ARM Cortex-M, RISC-V), and other embedded platforms.
			/// On newer embedded compilers, this can detect constant evaluation and enable constexpr-aware dispatch.
			/// On older GCC toolchains (such as AVR GCC 7.3 and STM32F1/MapleMini GCC 4.8.3), use the value-aware
			/// IsConstantEvaluated(a, ...) overloads which fall back to __builtin_constant_p.
			/// 
			/// Implementation notes:
			/// - Uses if consteval when the compiler provides it.
			/// - Uses __builtin_is_constant_evaluated when the compiler exposes it.
			/// - Falls back to false when neither mechanism is available.
			/// </summary>
			static constexpr bool IsConstantEvaluated()
			{
#if defined(__cpp_if_consteval)
				if consteval
				{
					return true;
				}
				return false;
#elif INTEGER_SIGNAL_HAS_IS_CONSTANT_EVALUATED
				return __builtin_is_constant_evaluated();
#else
				return false;
#endif
			}

			/// <summary>
			/// Value-aware constant-evaluation predicate for constexpr/runtime auto-dispatch.
			/// Uses IsConstantEvaluated() when natively supported, and falls back to __builtin_constant_p
			/// on older GCC/Clang toolchains (e.g. STM32F1/MapleMini GCC 4.8.3, AVR GCC 7.3.0) so constexpr
			/// contexts select the constexpr path while runtime calls keep optimized runtime dispatch.
			/// </summary>
#if INTEGER_SIGNAL_HAS_IS_CONSTANT_EVALUATED
			template<typename T>
			static constexpr bool IsConstantEvaluated(const T)
			{
				return IsConstantEvaluated();
			}

			template<typename T1, typename T2>
			static constexpr bool IsConstantEvaluated(const T1, const T2)
			{
				return IsConstantEvaluated();
			}
#elif defined(__GNUC__) || defined(__clang__)
			template<typename T>
			static constexpr bool IsConstantEvaluated(const T a)
			{
				return __builtin_constant_p(a);
			}

			template<typename T1, typename T2>
			static constexpr bool IsConstantEvaluated(const T1 a, const T2 b)
			{
				return __builtin_constant_p(a) && __builtin_constant_p(b);
			}
#else
			template<typename T>
			static constexpr bool IsConstantEvaluated(const T)
			{
				return false;
			}

			template<typename T1, typename T2>
			static constexpr bool IsConstantEvaluated(const T1, const T2)
			{
				return false;
			}
#endif

			/// <summary>
			/// Returns a compile-time capability tag reflecting whether IsConstantEvaluated() is true in a constant-evaluated context.
			/// Note: because template arguments are always constant-evaluated, this reflects compiler capability rather than dynamic call-site context.
			/// </summary>
			static constexpr typename evaluation_tag<IsConstantEvaluated()>::type GetEvaluationTag()
			{
				return typename evaluation_tag<IsConstantEvaluated()>::type();
			}

			/// <summary>
			/// Provides explicit tags for compile-time and runtime dispatch under TypeEvaluation::Dispatch.
			/// </summary>
			namespace Dispatch
			{
				struct CompileTimeTag {};
				struct RuntimeTag {};

				static constexpr CompileTimeTag GetCompileTimeTag()
				{
					return CompileTimeTag();
				}

#if defined(INTEGER_SIGNAL_EVALUATION_DISPATCH_TEST)
				/// <summary>
				/// Test-only instrumentation for runtime tag requests.
				/// </summary>
				namespace Test
				{
					static volatile uint16_t RuntimeTagRequests = 0;

					static inline void ResetRuntimeTagRequestCount()
					{
						RuntimeTagRequests = 0;
					}

					static inline uint16_t GetRuntimeTagRequestCount()
					{
						return RuntimeTagRequests;
					}
				}
#endif

				static inline RuntimeTag GetRuntimeTag()
				{
#if defined(INTEGER_SIGNAL_EVALUATION_DISPATCH_TEST)
					++Test::RuntimeTagRequests;
#endif
					return RuntimeTag();
				}
			}
		}

		namespace TypeSign
		{
			/// <summary>
			/// Type trait to detect unsigned types.
			/// </summary>
			template<typename T> struct is_unsigned { enum { value = false }; };
			template<> struct is_unsigned<unsigned char> { enum { value = true }; };
			template<> struct is_unsigned<unsigned short> { enum { value = true }; };
			template<> struct is_unsigned<unsigned int> { enum { value = true }; };
			template<> struct is_unsigned<unsigned long> { enum { value = true }; };
			template<> struct is_unsigned<unsigned long long> { enum { value = true }; };

			/// <summary>
			/// Type trait to detect signed types.
			/// </summary>
			template<typename T> struct is_signed { enum { value = false }; };
			template<> struct is_signed<signed char> { enum { value = true }; };
			template<> struct is_signed<short> { enum { value = true }; };
			template<> struct is_signed<int> { enum { value = true }; };
			template<> struct is_signed<long> { enum { value = true }; };
			template<> struct is_signed<long long> { enum { value = true }; };

			/// <summary>
			/// Provides a tag type for unsigned types for tag dispatch.
			/// Used to select implementation for unsigned/signed types.
			/// </summary>
			template<typename T> struct IsUnsignedType { typedef TypeDispatch::FalseType type; };
			template<> struct IsUnsignedType<unsigned char> { typedef TypeDispatch::TrueType type; };
			template<> struct IsUnsignedType<unsigned short> { typedef TypeDispatch::TrueType type; };
			template<> struct IsUnsignedType<unsigned int> { typedef TypeDispatch::TrueType type; };
			template<> struct IsUnsignedType<unsigned long> { typedef TypeDispatch::TrueType type; };
			template<> struct IsUnsignedType<unsigned long long> { typedef TypeDispatch::TrueType type; };

			/// <summary>
			/// make_unsigned / make_signed replacements (no <type_traits> dependency).
			/// Maps signed -> corresponding unsigned and unsigned -> identity.
			/// </summary>
			template<typename T> struct make_unsigned { using type = T; };
			template<> struct make_unsigned<signed char> { using type = unsigned char; };
			template<> struct make_unsigned<short> { using type = unsigned short; };
			template<> struct make_unsigned<int> { using type = unsigned int; };
			template<> struct make_unsigned<long> { using type = unsigned long; };
			template<> struct make_unsigned<long long> { using type = unsigned long long; };

			template<> struct make_unsigned<unsigned char> { using type = unsigned char; };
			template<> struct make_unsigned<unsigned short> { using type = unsigned short; };
			template<> struct make_unsigned<unsigned int> { using type = unsigned int; };
			template<> struct make_unsigned<unsigned long> { using type = unsigned long; };
			template<> struct make_unsigned<unsigned long long> { using type = unsigned long long; };

			/// <summary>
			/// make_signed: maps unsigned -> corresponding signed and signed -> identity.
			/// </summary>
			template<typename T> struct make_signed { using type = T; };
			template<> struct make_signed<unsigned char> { using type = signed char; };
			template<> struct make_signed<unsigned short> { using type = short; };
			template<> struct make_signed<unsigned int> { using type = int; };
			template<> struct make_signed<unsigned long> { using type = long; };
			template<> struct make_signed<unsigned long long> { using type = long long; };

			template<> struct make_signed<signed char> { using type = signed char; };
			template<> struct make_signed<short> { using type = short; };
			template<> struct make_signed<int> { using type = int; };
			template<> struct make_signed<long> { using type = long; };
			template<> struct make_signed<long long> { using type = long long; };
		}

		namespace TypeLimits
		{
			namespace Implementation
			{
				template<typename limit_t, typename T>
				static constexpr bool FitsIn(const T value, TypeDispatch::TrueType, TypeDispatch::TrueType)
				{
					using compare_t = typename TypeConditional::larger_type<T, limit_t>::type;

					return static_cast<compare_t>(value) <= static_cast<compare_t>(TypeLimits::type_limits<limit_t>::Max());
				}

				template<typename limit_t, typename T>
				static constexpr bool FitsIn(const T value, TypeDispatch::FalseType, TypeDispatch::FalseType)
				{
					using larger_t = typename TypeConditional::larger_type<T, limit_t>::type;
					using compare_t = typename TypeNext::next_int_type<larger_t>::type;

					return
						static_cast<compare_t>(value) >= static_cast<compare_t>(TypeLimits::type_limits<limit_t>::Min()) &&
						static_cast<compare_t>(value) <= static_cast<compare_t>(TypeLimits::type_limits<limit_t>::Max());
				}

				template<typename limit_t, typename T>
				static constexpr bool FitsIn(const T value, TypeDispatch::TrueType, TypeDispatch::FalseType)
				{
					// destination unsigned, source signed
					using larger_t = typename TypeConditional::larger_type<T, limit_t>::type;
					using compare_t = typename TypeNext::next_int_type<larger_t>::type;

					return
						static_cast<compare_t>(value) >= 0 &&
						static_cast<compare_t>(value) <= static_cast<compare_t>(TypeLimits::type_limits<limit_t>::Max());
				}

				template<typename limit_t, typename T>
				static constexpr bool FitsIn(const T value, TypeDispatch::FalseType, TypeDispatch::TrueType)
				{
					// destination signed, source unsigned
					using larger_t = typename TypeConditional::larger_type<T, limit_t>::type;
					using compare_t = typename TypeNext::next_int_type<larger_t>::type;

					return static_cast<compare_t>(value) <= static_cast<compare_t>(TypeLimits::type_limits<limit_t>::Max());
				}
			}

			template<typename limit_t, typename T>
			static constexpr bool FitsIn(const T value)
			{
				using limit_sign_t = typename TypeSign::IsUnsignedType<limit_t>::type;
				using value_sign_t = typename TypeSign::IsUnsignedType<T>::type;

				return Implementation::FitsIn<limit_t>(value, limit_sign_t(), value_sign_t());
			}
		}
	}
}
#endif