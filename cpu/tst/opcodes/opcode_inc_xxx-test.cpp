
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_inc_x(int carryin, int value, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov x,#" + std::to_string(value) + "\n" +
        "-\n" +
        "inc x\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 4, 0xFFFF, 0, expectedValue, 0, expectedFlags);
}

TEST(cpu_tests, opcode_inc_x)
{
    test_opcode_inc_x(0, 0, 1, FLAGS_NONE);
    test_opcode_inc_x(1, 0, 1, FLAGS_C);
    test_opcode_inc_x(0, 127, 128, FLAGS_N);
    test_opcode_inc_x(0, 255, 0, FLAGS_Z);
    test_opcode_inc_x(1, 255, 0, FLAGS_CZ);
}

static void test_opcode_inc_abs(int carryin, int value, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1000, value);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        std::string(carryin ? "sec\n" : "clc\n") +
        "-\n" +
        "inc $1000\n");

    // assert
    EXPECT_EQ(cycles, 5);
    verifyRegisters(cpu, 4, 0xFFFF, 0, 0, 0, expectedFlags);
    EXPECT_EQ(ram.getword(0x1000), expectedValue);
}

TEST(cpu_tests, opcode_inc_abs)
{
    test_opcode_inc_abs(0, 0, 1, FLAGS_NONE);
    test_opcode_inc_abs(1, 0, 1, FLAGS_C);
    test_opcode_inc_abs(0, 127, 128, FLAGS_N);
    test_opcode_inc_abs(0, 255, 0, FLAGS_Z);
    test_opcode_inc_abs(1, 255, 0, FLAGS_CZ);
}
