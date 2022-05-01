
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"


TEST(cpu_tests, opcode_nop_1)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #1\n"
        "mov x, #2\n"
        "-\n"
        "nop");

    // assert
    EXPECT_EQ(cycles, 1);
    verifyRegisters(cpu, 9, 0xFFFF, 0x01, 0x02, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_nop_2)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #1\n"
        "mov x, #200\n"
        "-\n"
        "nop");

    // assert
    EXPECT_EQ(cycles, 1);
    verifyRegisters(cpu, 9, 0xFFFF, 0x01, 200, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_nop_3)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #1\n"
        "mov x, #0\n"
        "-\n"
        "nop");

    // assert
    EXPECT_EQ(cycles, 1);
    verifyRegisters(cpu, 9, 0xFFFF, 0x01, 0, 0, FLAGS_Z);
}

