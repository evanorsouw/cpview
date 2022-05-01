
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_jns_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #200\n"
        "-\n"
        "jns 10\n"
        "mov a, #0\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 200, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_jns_not_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #200\n"
        "-\n"
        "jns 10\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 200, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_jnc_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #1\n"
        "-\n"
        "jnc 10\n"
        "mov a, #0\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 1, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_jnc_not_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #200\n"
        "-\n"
        "jnc 6\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2 + cpu.getInstruction("mov a,#200").size());
    verifyRegisters(cpu, 10, 0xFFFF, 200, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_jzs_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #0\n"
        "-\n"
        "jzs 10\n"
        "mov a, #250\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 0, 0, 0, FLAGS_Z);
}

TEST(cpu_tests, opcode_jzs_not_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #1\n"
        "-\n"
        "jzs 6\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2 + cpu.getInstruction("mov a,#200").size());
    verifyRegisters(cpu, 10, 0xFFFF, 200, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_jzc_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #1\n"
        "-\n"
        "jzc 10\n"
        "mov a, #250\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 10, 0xFFFF, 1, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_jzc_not_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a, #0\n"
        "-\n"
        "jzc 6\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2 + cpu.getInstruction("mov a,#200").size());
    verifyRegisters(cpu, 10, 0xFFFF, 200, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_jcs_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "sec\n"
        "-\n"
        "jcs 9\n"
        "mov a, #1\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 0, FLAGS_C);
}

TEST(cpu_tests, opcode_jcs_not_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "clc\n"
        "-\n"
        "jcs 9\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2 + cpu.getInstruction("mov a,#200").size());
    verifyRegisters(cpu, 9, 0xFFFF, 200, 0, 0, FLAGS_N);
}

TEST(cpu_tests, opcode_jcc_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "clc\n"
        "-\n"
        "jcc 9\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_jcc_not_taken)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "sec\n"
        "-\n"
        "jcc 5\n"
        "mov a, #200\n");

    // assert
    EXPECT_EQ(cycles, 2 + cpu.getInstruction("mov a,#200").size());
    verifyRegisters(cpu, 9, 0xFFFF, 200, 0, 0, FLAGS_CN);
}

