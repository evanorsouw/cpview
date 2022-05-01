
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_pop_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov x,#99\n"
        "psh x\n"
        "-\n"
        "pop a\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 8, 0xFFFF, 99, 99, 0x00, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0xFFFF), 99);
}

TEST(cpu_tests, opcode_pop_x)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#99\n"
        "psh a\n"
        "-\n"
        "pop x\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 8, 0xFFFF, 99, 99, 0x00, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0xFFFF), 99);
}

TEST(cpu_tests, opcode_pop_y)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#99\n"
        "psh a\n"
        "-\n"
        "pop y\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 8, 0xFFFF, 99, 0, 99, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0xFFFF), 99);
}

static void test_opcode_pop_flags(uint8_t flags, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string() +
        "mov a,#" + std::to_string(flags) + "\n"
        "psh a\n"
        "-\n"
        "pop flags\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 8, 0xFFFF, flags, 0, 0, expectedFlags);
    EXPECT_EQ(ram.getword(0xFFFF), flags);
}

TEST(cpu_tests, opcode_pop_flags)
{
    test_opcode_pop_flags(0, FLAGS_NONE);
    test_opcode_pop_flags(1, FLAGS_N);
    test_opcode_pop_flags(2, FLAGS_Z);
    test_opcode_pop_flags(3, FLAGS_ZN);
    test_opcode_pop_flags(4, FLAGS_C);
    test_opcode_pop_flags(5, FLAGS_CN);
    test_opcode_pop_flags(6, FLAGS_CZ);
    test_opcode_pop_flags(7, FLAGS_CZN);
    test_opcode_pop_flags(255, FLAGS_CZN);
}
