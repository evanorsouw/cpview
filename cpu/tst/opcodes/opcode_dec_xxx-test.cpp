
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
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov x,#" + std::to_string(value) + "\n" +
        "mov y,#33\n" +
        "-\n" +
        "dec x\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 0, expectedValue, 33, expectedFlags);
}

TEST(cpu_tests, opcode_dec_x)
{
    test_opcode_dec_x(0, 1, 0, FLAGS_Z);
    test_opcode_dec_x(1, 1, 0, FLAGS_CZ);
    test_opcode_dec_x(0, 128, 127, FLAGS_NONE);
    test_opcode_dec_x(0, 0, 255, FLAGS_N);
    test_opcode_dec_x(1, 0, 255, FLAGS_CN);
}

static void test_opcode_dec_y(int carryin, int value, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov y,#" + std::to_string(value) + "\n" +
        "mov x,#33\n" +
        "-\n" +
        "dec y\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 0, 33, expectedValue, expectedFlags);
}

TEST(cpu_tests, opcode_dec_y)
{
    test_opcode_dec_y(0, 1, 0, FLAGS_Z);
    //test_opcode_dec_y(1, 1, 0, FLAGS_CZ);
    //test_opcode_dec_y(0, 128, 127, FLAGS_NONE);
    //test_opcode_dec_y(0, 0, 255, FLAGS_N);
    //test_opcode_dec_y(1, 0, 255, FLAGS_CN);
}

static void test_opcode_dec_abs(int carryin, int value, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1000, value);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "-\n" +
        "dec $1000\n");

    // assert
    EXPECT_EQ(cycles, 5);
    verifyRegisters(cpu, 8, 0xFFFF, 0, 0, 0, expectedFlags);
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
