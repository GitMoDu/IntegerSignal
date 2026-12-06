

#define SERIAL_BAUD_RATE 115200

#define INTEGER_SIGNAL_EVALUATION_DISPATCH_TEST

//#define INTEGER_TRIGONOMETRY_LUT INTEGER_TRIGONOMETRY_LUT_TINY
#define INTEGER_SIGNAL_DISABLE_ACCELERATION
#define EXTENDED_UNIT_TESTS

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
	Serial.println();
	Serial.println();


	static constexpr uint32_t MaxIterations = 1000;

	bool pass = true;


	Serial.flush();

	pass &= IntegerSignal::TypeTraits::Test::RunTests();
	pass &= IntegerSignal::Operation::Test::RunTests();
	pass &= IntegerSignal::UIntSize::Test::RunTests();
	pass &= IntegerSignal::BitScale::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::SquareRoot::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::Color::Test::RunTests();
	pass &= IntegerSignal::Color::Test::OklchSaturation::RunTests();

#if !defined(ARDUINO_ARCH_AVR) // AVR doesn't have enought flash for all tests at the same time, pick a few or run a better micro.
	pass &= IntegerSignal::FixedPoint::FactorScale::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::FixedPoint::ScalarFraction::Test::RunTests<MaxIterations>();

	pass &= IntegerSignal::Trigonometry::Tangent::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::Trigonometry::Sine::Test::RunTests<MaxIterations>();

	pass &= IntegerSignal::Filters::LowPass::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::Filters::Ema::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::Filters::Dema::Test::RunTests<MaxIterations>();
	pass &= IntegerSignal::Filters::Template::SignedTest::RunTests<MaxIterations>();
	pass &= IntegerSignal::Filters::Template::StrengthTest::RunTests<MaxIterations>();

	pass &= IntegerSignal::Curves::LinearInterpolate::Test::RunTests();
#endif


	if (pass)
	{
		Serial.println();
		Serial.println();
		Serial.println(F("Integer Signal all major tests PASSED."));
		Serial.println();
		Serial.println();

		Serial.flush();
		delay(5000);

#if defined(EXTENDED_UNIT_TESTS)
		Serial.println(F("Starting Long running exhaustive tests, don't wait up."));
		Serial.println();

		pass &= IntegerSignal::BitScale::Test::RunExhaustive();
		pass &= IntegerSignal::SquareRoot::Test::RunExhaustive();
		pass &= IntegerSignal::FixedPoint::FactorScale::Test::RunExhaustive();
		pass &= IntegerSignal::FixedPoint::ScalarFraction::Test::RunExhaustive();

		if (pass)
		{
			Serial.println();
			Serial.println();
			Serial.println(F("Integer Signal all Long running exhaustive tests PASSED."));
			Serial.println();
			Serial.println();
		}
		else
		{
			Serial.println();
			Serial.println();
			Serial.println(F("Integer Signal long running tests FAILED."));
			Serial.println();
		}
	}
	else
	{
		Serial.println();
		Serial.println();
		Serial.println(F("Integer Signal major tests FAILED."));
		Serial.println();
		Serial.println();
#endif
	}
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


