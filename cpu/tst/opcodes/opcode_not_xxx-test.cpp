#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_not_a(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov a,#" + std::to_string(value) + "\n"
		"-\n"
		"not a");

	// assert
	EXPECT_EQ(cycles, 2);
	verifyRegisters(cpu, 7, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_not_a)
{
	test_opcode_not_a(0x00, 0xFF, FLAGS_N);
	test_opcode_not_a(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_a(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_abs(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"not 1234");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 7, 0xFFFF, 0, 0, 0, expectedFlags);
	EXPECT_EQ(ram.getword(1234), expectedValue);
}

TEST(cpu_tests, opcode_not_abs)
{
	test_opcode_not_abs(0x00, 0xFF, FLAGS_N);
	test_opcode_not_abs(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_abs(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_idx(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov x,#200\n"
		"-\n"
		"not 1234+x");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 9, 0xFFFF, 0, 200, 0, expectedFlags);
	EXPECT_EQ(ram.getword(1234 + 200), expectedValue);
}

TEST(cpu_tests, opcode_not_idx)
{
	test_opcode_not_idx(0x00, 0xFF, FLAGS_N);
	test_opcode_not_idx(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_idx(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_idy(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov y,#200\n"
		"-\n"
		"not 1234+y");

	// assert
	EXPECT_EQ(cycles, 5);
	verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 200, expectedFlags);
	EXPECT_EQ(ram.getword(1234 + 200), expectedValue);
}

TEST(cpu_tests, opcode_not_idy)
{
	test_opcode_not_idy(0x00, 0xFF, FLAGS_N);
	test_opcode_not_idy(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_idy(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_indidx(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, 0x23, 0x24);
	ram.setword(0x2324 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov x,#200\n"
		"-\n"
		"not (1234)+x");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 9, 0xFFFF, 0, 200, 0, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324 + 200), expectedValue);
}

TEST(cpu_tests, opcode_not_indidx)
{
	test_opcode_not_indidx(0x00, 0xFF, FLAGS_N);
	test_opcode_not_indidx(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_indidx(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_indidy(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234, 0x23, 0x24);
	ram.setword(0x2324 + 200, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov y,#200\n"
		"-\n"
		"not (1234)+y");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 200, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324 + 200), expectedValue);
}

TEST(cpu_tests, opcode_not_indidy)
{
	test_opcode_not_indidy(0x00, 0xFF, FLAGS_N);
	test_opcode_not_indidy(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_indidy(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_idxind(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234+200, 0x23, 0x24);
	ram.setword(0x2324, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov x,#200\n"
		"-\n"
		"not (1234+x)");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 9, 0xFFFF, 0, 200, 0, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324), expectedValue);
}

TEST(cpu_tests, opcode_not_idxind)
{
	test_opcode_not_idxind(0x00, 0xFF, FLAGS_N);
	test_opcode_not_idxind(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_idxind(0xAA, 0x55, FLAGS_NONE);
}

static void test_opcode_not_idyind(uint8_t value, int expectedValue, int expectedFlags)
{
	// arrange
	auto cpu = createCPU();
	sim::memory ram(cpu.getsystem(), 16, 8);
	ram.setword(1234 + 200, 0x23, 0x24);
	ram.setword(0x2324, value);

	// act
	auto cycles = executeTillEnd(cpu, ram,
		".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
		"mov y,#200\n"
		"-\n"
		"not (1234+y)");

	// assert
	EXPECT_EQ(cycles, 7);
	verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 200, expectedFlags);
	EXPECT_EQ(ram.getword(0x2324), expectedValue);
}

TEST(cpu_tests, opcode_not_idyind)
{
	test_opcode_not_idyind(0x00, 0xFF, FLAGS_N);
	test_opcode_not_idyind(0xFF, 0x00, FLAGS_Z);
	test_opcode_not_idyind(0xAA, 0x55, FLAGS_NONE);
}