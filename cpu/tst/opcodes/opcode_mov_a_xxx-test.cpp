
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_mov_a_imm_1)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, #0");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 2, 0xFFFF, 0, 0, 0, FLAGS_Z);
}

TEST(cpu_tests, opcode_mov_a_imm_2)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, #127");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 2, 0xFFFF, 127, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_abs_1)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 23);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, 1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 3, 0xFFFF, 23, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_abs_2)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 230);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, 1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 3, 0xFFFF, 230, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_mov_a_idx)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, 23);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov x,#200\n"
        "-\n"
        "mov a, 1234+x");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 5, 0xFFFF, 23, 200, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_idy)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, 23);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov y,#200\n"
        "-\n"
        "mov a, 1234+y");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 5, 0xFFFF, 23, 0, 200, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_ind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324, 56);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a, (1234)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 3, 0xFFFF, 56, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_indidx)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324 + 200, 56);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov x, #200\n"
        "-\n"
        "mov a, (1234)+x");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 5, 0xFFFF, 56, 200, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_indidy)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324 + 200, 56);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov y, #200\n"
        "-\n"
        "mov a, (1234)+y");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 5, 0xFFFF, 56, 0, 200, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_idxind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234+200, 0x23, 0x24);
    ram.setword(0x2324, 56);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov x, #200\n"
        "-\n"
        "mov a, (1234+x)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 5, 0xFFFF, 56, 200, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_mov_a_idyind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, 0x23, 0x24);
    ram.setword(0x2324, 56);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov y, #200\n"
        "-\n"
        "mov a, (1234+y)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 5, 0xFFFF, 56, 0, 200, FLAGS_NONE);
}

