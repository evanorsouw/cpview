#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_ror_a(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov a,#" + std::to_string(value) + "\n"
		"-\n"
		"ror a");

	// assert
	EXPECT_EQ(cycles, 2);
	verifyRegisters(cpu, 8, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_ror_a)
{
	test_opcode_ror_a(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_a(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_a(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_a(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_a(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_a(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_abs(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"-\n"
		"ror 1234");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 8, 0xFFFF, 0, 0, 0, expectedFlags);
	EXPECT_EQ(ram.getword(1234), expectedValue);
}

TEST(cpu_tests, opcode_ror_abs)
{
	test_opcode_ror_abs(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_abs(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_abs(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_abs(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_abs(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_abs(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_idx(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") + 
		"mov x,#200\n"
		"-\n"
		"ror 1234+x");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 10, 0xFFFF, 0, 200, 0, expectedFlags);
	EXPECT_EQ(ram.getword(1234 + 200), expectedValue);
}

TEST(cpu_tests, opcode_ror_idx)
{
	test_opcode_ror_idx(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_idx(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_idx(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_idx(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_idx(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_idx(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_idy(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov y,#200\n"
		"-\n"
		"ror 1234+y");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 10, 0xFFFF, 0, 0, 200, expectedFlags);
	EXPECT_EQ(ram.getword(1234 + 200), expectedValue);
}

TEST(cpu_tests, opcode_ror_idy)
{
	test_opcode_ror_idy(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_idy(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_idy(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_idy(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_idy(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_idy(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_indidx(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, 0x23, 0x24);
	ram.setword(0x2324 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov x,#200\n"
		"-\n"
		"ror (1234)+x");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 10, 0xFFFF, 0, 200, 0, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324 + 200), expectedValue);
}

TEST(cpu_tests, opcode_ror_indidx)
{
	test_opcode_ror_indidx(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_indidx(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_indidx(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_indidx(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_indidx(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_indidx(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_indidy(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, 0x23, 0x24);
	ram.setword(0x2324 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov y,#200\n"
		"-\n"
		"ror (1234)+y");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 10, 0xFFFF, 0, 0, 200, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324 + 200), expectedValue);
}

TEST(cpu_tests, opcode_ror_indidy)
{
	test_opcode_ror_indidy(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_indidy(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_indidy(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_indidy(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_indidy(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_indidy(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_idxind(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234+200, 0x23, 0x24);
	ram.setword(0x2324, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov x,#200\n"
		"-\n"
		"ror (1234+x)");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 10, 0xFFFF, 0, 200, 0, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324), expectedValue);
}

TEST(cpu_tests, opcode_ror_idxind)
{
	test_opcode_ror_idxind(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_idxind(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_idxind(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_idxind(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_idxind(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_idxind(0, 0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_ror_idyind(int carryin, uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234 + 200, 0x23, 0x24);
	ram.setword(0x2324, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
		std::string(carryin ? "sec\n" : "clc\n") +
		"mov y,#200\n"
		"-\n"
		"ror (1234+y)");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 10, 0xFFFF, 0, 0, 200, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324), expectedValue);
}

TEST(cpu_tests, opcode_ror_idyind)
{
	test_opcode_ror_idyind(0, 0x80, 0x40, FLAGS_NONE);
	test_opcode_ror_idyind(0, 0x01, 0x00, FLAGS_CZ);
	test_opcode_ror_idyind(1, 0x80, 0xC0, FLAGS_N);
	test_opcode_ror_idyind(0, 0xFF, 0x7F, FLAGS_C);
	test_opcode_ror_idyind(1, 0xFF, 0xFF, FLAGS_CN);
	test_opcode_ror_idyind(0, 0xAA, 0x55, FLAGS_NONE);
}