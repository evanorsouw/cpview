
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_dec_x(int carryin, int value, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov x,#" + std::to_string(value) + "\n" +
        "-\n" +
        "dec x\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 4, 0xFFFF, 0, expectedValue, 0, expectedFlags);
}

TEST(cpu_tests, opcode_dec_x)
{
    test_opcode_dec_x(0, 1, 0, FLAGS_Z);
    test_opcode_dec_x(1, 1, 0, FLAGS_CZ);
    test_opcode_dec_x(0, 128, 127, FLAGS_NONE);
    test_opcode_dec_x(0, 0, 255, FLAGS_N);
    test_opcode_dec_x(1, 0, 255, FLAGS_CN);
}

static void test_opcode_dec_abs(int carryin, int value, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1000, value);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        std::string(carryin ? "sec\n" : "clc\n") +
        "-\n" +
        "dec $1000\n");

    // assert
    EXPECT_EQ(cycles, 5);
    verifyRegisters(cpu, 4, 0xFFFF, 0, 0, 0, expectedFlags);
    EXPECT_EQ(ram.getword(0x1000), expectedValue);
}

TEST(cpu_tests, opcode_dec_abs)
{
    test_opcode_dec_abs(0, 1, 0, FLAGS_Z);
    test_opcode_dec_abs(1, 1, 0, FLAGS_CZ);
    test_opcode_dec_abs(0, 128, 127, FLAGS_NONE);
    test_opcode_dec_abs(0, 0, 255, FLAGS_N);
    test_opcode_dec_abs(1, 0, 255, FLAGS_CN);
}
