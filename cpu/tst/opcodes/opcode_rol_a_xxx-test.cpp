#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_rol_a(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov a,#" + std::to_string(value) + "\n"
		"-\n"
		"rol a");

	// assert
	EXPECT_EQ(cycles, 2);
	verifyRegisters(cpu, 4, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_rol_a)
{
	test_opcode_rol_a(0, 0x01, 0x02, FLAGS_NONE);
	test_opcode_rol_a(0, 0x80, 0x00, FLAGS_CZ);
	test_opcode_rol_a(1, 0x01, 0x03, FLAGS_NONE);
	test_opcode_rol_a(0, 0xFF, 0xFE, FLAGS_CN);
	test_opcode_rol_a(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_rol_a(0, 0x55, 0xAA, FLAGS_N);
}

static void test_opcode_rol_abs(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		std::string(carryin ? "sec\n" : "clc\n") +
		"-\n"
		"rol 1234");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 4, 0xFFFF, 0, 0, 0, expectedFlags);
	EXPECT_EQ(ram.getword(1234), expectedValue);
}

TEST(cpu_tests, opcode_rol_abs)
{
	test_opcode_rol_abs(0, 0x01, 0x02, FLAGS_NONE);
	test_opcode_rol_abs(0, 0x80, 0x00, FLAGS_CZ);
	test_opcode_rol_abs(1, 0x01, 0x03, FLAGS_NONE);
	test_opcode_rol_abs(0, 0xFF, 0xFE, FLAGS_CN);
	test_opcode_rol_abs(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_rol_abs(0, 0x55, 0xAA, FLAGS_N);
}

