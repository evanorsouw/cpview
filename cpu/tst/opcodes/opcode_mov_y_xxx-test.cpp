
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_mov_y_imm_1)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov y, #0");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 2, 0xFFFF, 0, 0, 0, FLAGS_Z);
}

TEST(cpu_tests, opcode_mov_y_imm_2)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov y, #127");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 2, 0xFFFF, 0, 0, 127, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_y_abs_1)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 23);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y, 1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 7, 0xFFFF, 0, 0, 23, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_y_abs_2)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 230);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y, 1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 7, 0xFFFF, 0, 0, 230, FLAGS_N);
}

TEST(cpu_tests, opcode_mov_y_ind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324, 56);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y, (1234)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 7, 0xFFFF, 0, 0, 56, FLAGS_NONE);
}
