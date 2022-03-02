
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
        "mov a, #1\n"
        "mov x, #2\n",
        "nop");

    // assert
    ASSERT_EQ(cycles, 1);
    verifyRegisters("nop", cpu, 0x0005, 0xFFFF, 0x01, 0x02, 0x00);
}

TEST(cpu_tests, opcode_nop_2)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, #1\n"
        "mov x, #200\n",
        "nop");

    // assert
    ASSERT_EQ(cycles, 1);
    verifyRegisters("nop", cpu, 0x0005, 0xFFFF, 0x01, 200, 0b0001);
}

TEST(cpu_tests, opcode_nop_3)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, #1\n"
        "mov x, #0\n",
        "nop");

    // assert
    ASSERT_EQ(cycles, 1);
    verifyRegisters("nop", cpu, 0x0005, 0xFFFF, 0x01, 0, 0b0010);
}

