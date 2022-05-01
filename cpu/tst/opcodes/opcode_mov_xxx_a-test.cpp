
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_mov_abs_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #23\n"
        "-\n"
        "mov 1234,a");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 9, 0xFFFF, 23, 0, 0, FLAGS_NONE);
    EXPECT_EQ(ram.getword(1234), 23);
}

TEST(cpu_tests, opcode_mov_idx_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#23\n"
        "mov x,#200\n"
        "-\n"
        "mov 1234+x,a");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 11, 0xFFFF, 23, 200, 0, FLAGS_N);
    EXPECT_EQ(ram.getword(1234+200), 23);
}

TEST(cpu_tests, opcode_mov_idy_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#23\n"
        "mov Y,#200\n"
        "-\n"
        "mov 1234+Y,a");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 11, 0xFFFF, 23, 0, 200, FLAGS_N);
    EXPECT_EQ(ram.getword(1234 + 200), 23);
}

TEST(cpu_tests, opcode_mov_ind_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#23\n"
        "-\n"
        "mov (1234), a");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 9, 0xFFFF, 23, 0, 0, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0x2324), 23);
}

TEST(cpu_tests, opcode_mov_indidx_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #56\n"
        "mov x, #200\n"
        "-\n"
        "mov (1234)+x,a");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, 56, 200, 0, FLAGS_N);
    EXPECT_EQ(ram.getword(0x2324+200), 56);
}

TEST(cpu_tests, opcode_mov_indidy_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #56\n"
        "mov y, #200\n"
        "-\n"
        "mov (1234)+y,a");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, 56, 0, 200, FLAGS_N);
    EXPECT_EQ(ram.getword(0x2324 + 200), 56);
}

TEST(cpu_tests, opcode_mov_idxind_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234+200, 0x23, 0x24);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov x, #200\n"
        "mov a, #56\n"
        "-\n"
        "mov (1234+x), a");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, 56, 200, 0, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0x2324), 56);
}

TEST(cpu_tests, opcode_mov_idyind_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, 0x23, 0x24);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y, #200\n"
        "mov a, #56\n"
        "-\n"
        "mov (1234+y), a");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, 56, 0, 200, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0x2324), 56);
}

TEST(cpu_tests, opcode_mov_sprel_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #0\n"
        "psh a\n"
        "psh a\n"
        "psh a\n"
        "mov a, #56\n"
        "mov x,#0\n"
        "-\n"
        "mov sp+2, a");

    // assert
    EXPECT_EQ(cycles, 3);
    verifyRegisters(cpu, 15, 0xFFFC, 56, 0, 0, FLAGS_Z);
    EXPECT_EQ(ram.getword(0xFFFE), 56);
}

TEST(cpu_tests, opcode_mov_spidx_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #0\n"
        "psh a\n"
        "psh a\n"
        "psh a\n"
        "mov a,#56\n"
        "mov x,#2\n"
        "mov y,#0\n"
        "-\n"
        "mov sp+x, a");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 16, 0xFFFC, 56, 2, 0, FLAGS_Z);
    EXPECT_EQ(ram.getword(0xFFFE), 56);
}

TEST(cpu_tests, opcode_mov_spidy_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #0\n"
        "psh a\n"
        "psh a\n"
        "psh a\n"
        "mov a, #56\n"
        "mov y,#2\n"
        "mov x,#0\n"
        "-\n"
        "mov sp+y, a");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 16, 0xFFFC, 56, 0, 2, FLAGS_Z);
    EXPECT_EQ(ram.getword(0xFFFE), 56);
}
