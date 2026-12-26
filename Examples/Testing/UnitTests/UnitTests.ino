

#define SERIAL_BAUD_RATE 115200

#define INTEGER_SIGNAL_EVALUATION_DISPATCH_TEST

//#define INTEGER_TRIGONOMETRY_LUT INTEGER_TRIGONOMETRY_LUT_TINY
//#define INTEGER_SIGNAL_DISABLE_ACCELERATION

// Disabled by default; enable long-running exhaustive tests for selected groups.
//#define EXHAUSTIVE_UNIT_TESTS

#define UNIT_TEST_CORE              (1UL << 0)
#define UNIT_TEST_BITSCALE          (1UL << 1)
#define UNIT_TEST_SQRT              (1UL << 2)
#define UNIT_TEST_FACTOR_SCALE      (1UL << 3)
#define UNIT_TEST_FRACTION          (1UL << 4)
#define UNIT_TEST_SINE              (1UL << 5)
#define UNIT_TEST_TANGENT           (1UL << 6)
#define UNIT_TEST_LOWPASS           (1UL << 7)
#define UNIT_TEST_EMA               (1UL << 8)
#define UNIT_TEST_DEMA              (1UL << 9)
#define UNIT_TEST_FILTER_WRAPPERS   (1UL << 10)
#define UNIT_TEST_CURVES            (1UL << 11)
#define UNIT_TEST_COLOR             (1UL << 12)
#define UNIT_TEST_OKLCH_SATURATION  (1UL << 13)
#define UNIT_TEST_EVENLAB           (1UL << 14)
#define UNIT_TEST_EVENLAB_REFERENCE (1UL << 15)
#define UNIT_TEST_ALL               ((1UL << 16) - 1)

// Set UNIT_TEST_GROUPS to one group or a bitwise OR of groups; see README.md.
#ifndef UNIT_TEST_GROUPS
#if defined(ARDUINO_ARCH_AVR)
#define UNIT_TEST_GROUPS UNIT_TEST_COLOR
#else
#define UNIT_TEST_GROUPS UNIT_TEST_ALL
#endif
#endif

#if (UNIT_TEST_GROUPS == 0) || ((UNIT_TEST_GROUPS & ~UNIT_TEST_ALL) != 0)
#error UNIT_TEST_GROUPS must select one or more valid test groups.
#endif

#include <Arduino.h>
#include <IntegerSignalTesting.h> // Replaces IntegerSignal.h with testing features enabled. Must be included before any other IntegerSignal headers.
#include <IntegerTrigonometry16.h>
#include <IntegerTrigonometry.h>

#include "TypeTraitsTest.h"
#include "OperationTest.h"
#include "BitScaleTest.h"
#include "UIntSizeTest.h"

#include "SquareRootTest.h"

#include "SineTest.h"
#include "TangentTest.h"

#include "FixedPointScaleTest.h"
#include "FixedPointFractionTest.h"

#include "LowPassFilterTest.h"
#include "EmaFilterTest.h"
#include "DemaFilterTest.h"
#include "SignedFilterTest.h"
#include "StrengthFilterTest.h"
#include "ColorTest.h"
#include "OklchSaturationTest.h"
#include "EvenlabUnitTest.h"
#if UNIT_TEST_GROUPS & UNIT_TEST_EVENLAB_REFERENCE
#include "EvenlabTest.h"
#endif
#include "LinearInterpolateTest.h"

inline void PrintPlaform();

void setup()
{
	Serial.begin(SERIAL_BAUD_RATE);
	while (!Serial)
		;
	delay(1000);

	Serial.println();
	Serial.println();
	Serial.println(F("Integer Signal Unit Testing"));
	Serial.print('\t');
	PrintPlaform();
	Serial.print(F("Test group mask: "));
	Serial.println(uint32_t(UNIT_TEST_GROUPS));
#if UNIT_TEST_GROUPS == UNIT_TEST_COLOR
	Serial.println(F("Selected: UNIT_TEST_COLOR only; other groups are not run."));
#endif
	Serial.println();
	Serial.println();


	static constexpr uint32_t MaxIterations = 1000;

	bool pass = true;


	Serial.flush();

	#if UNIT_TEST_GROUPS & UNIT_TEST_CORE
	pass &= IntegerSignal::TypeTraits::Test::RunTests();
	pass &= IntegerSignal::Operation::Test::RunTests();
	pass &= IntegerSignal::UIntSize::Test::RunTests();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_BITSCALE
	pass &= IntegerSignal::BitScale::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_SQRT
	pass &= IntegerSignal::SquareRoot::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_COLOR
	pass &= IntegerSignal::Color::Test::RunTests();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_OKLCH_SATURATION
	pass &= IntegerSignal::Color::Test::OklchSaturation::RunTests();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_EVENLAB
	pass &= IntegerSignal::Color::Test::EvenlabUnitTest::RunTests();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_EVENLAB_REFERENCE
	pass &= IntegerSignal::Color::Test::EvenlabTest::RunTests();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_FACTOR_SCALE
	pass &= IntegerSignal::FixedPoint::FactorScale::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_FRACTION
	pass &= IntegerSignal::FixedPoint::ScalarFraction::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_TANGENT
	pass &= IntegerSignal::Trigonometry::Tangent::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_SINE
	pass &= IntegerSignal::Trigonometry::Sine::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_LOWPASS
	pass &= IntegerSignal::Filters::LowPass::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_EMA
	pass &= IntegerSignal::Filters::Ema::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_DEMA
	pass &= IntegerSignal::Filters::Dema::Test::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_FILTER_WRAPPERS
	pass &= IntegerSignal::Filters::Template::SignedTest::RunTests<MaxIterations>();
	pass &= IntegerSignal::Filters::Template::StrengthTest::RunTests<MaxIterations>();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_CURVES
	pass &= IntegerSignal::Curves::LinearInterpolate::Test::RunTests();
#endif

#if defined(EXHAUSTIVE_UNIT_TESTS) && (UNIT_TEST_GROUPS & (UNIT_TEST_SQRT | UNIT_TEST_FACTOR_SCALE | UNIT_TEST_FRACTION))
	if (pass)
	{
		Serial.println(F("Starting selected long-running exhaustive tests..."));
#if UNIT_TEST_GROUPS & UNIT_TEST_SQRT
		pass &= IntegerSignal::SquareRoot::Test::RunExhaustive();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_FACTOR_SCALE
		pass &= IntegerSignal::FixedPoint::FactorScale::Test::RunExhaustive();
#endif
#if UNIT_TEST_GROUPS & UNIT_TEST_FRACTION
		pass &= IntegerSignal::FixedPoint::ScalarFraction::Test::RunExhaustive();
#endif
	}
	else
	{
		Serial.println(F("Skipping exhaustive tests because selected tests failed."));
	}
#endif

	Serial.println();
	Serial.println(pass ? F("Integer Signal selected tests PASSED.") : F("Integer Signal selected tests FAILED."));
	Serial.flush();
}

void loop()
{}


void PrintPlaform()
{
#if defined(ARDUINO_ARCH_AVR)
	Serial.print(F("AVR"));
#elif defined(ARDUINO_ARCH_STM32F1) || defined(ARDUINO_ARCH_STM32)
	Serial.print(F("STM32 F1"));
#elif defined(ARDUINO_ARCH_STM32F4)
	Serial.print(F("STM32 F4"));
#elif defined(ARDUINO_ARCH_RP2040)
#if defined(PICO_RP2350)
	Serial.print(F("RP2350"));
#else
	Serial.print(F("RP2040"));
#endif
#elif defined(ARDUINO_ARCH_NRF52)
	Serial.print(F("NRF52840"));
#elif defined(ARDUINO_ARCH_ESP32)
	Serial.print(F("ESP32"));
#endif

	Serial.print(F(" ("));
#if defined(__AVR__)
	Serial.print(F("AVR"));
#elif defined(ARDUINO_ARCH_ESP32)
#if defined(__riscv)
	Serial.print(F("RISC-V"));
#elif defined(__XTENSA__)
	Serial.print(F("Xtensa"));
#else
	Serial.print(F("generic"));
#endif
#elif defined(__riscv)
	Serial.print(F("RISC-V"));
#elif defined(__aarch64__) || defined(__arm__) || defined(__thumb__) || defined(__ARM_ARCH)
	Serial.print(F("ARM"));
#else
	Serial.print(F("generic"));
#endif
	Serial.print(F(") @ "));
	Serial.print(F_CPU / 1000000UL);
	Serial.println(F(" MHz"));
}


