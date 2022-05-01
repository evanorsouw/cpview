
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_psh_a)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#$cc\n"
        "mov x,#$dd\n"
        "mov y,#$ee\n"
        "-\n"
        "psh a\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 11, 0xFFFE, 0xcc, 0xdd, 0xee, FLAGS_N);
    EXPECT_EQ(ram.getword(0xFFFF), 0xcc);
}

TEST(cpu_tests, opcode_psh_x)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#$cc\n"
        "mov x,#$dd\n"
        "mov y,#$ee\n"
        "-\n"
        "psh x\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 11, 0xFFFE, 0xcc, 0xdd, 0xee, FLAGS_N);
    EXPECT_EQ(ram.getword(0xFFFF), 0xdd);
}

TEST(cpu_tests, opcode_psh_y)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#$cc\n"
        "mov x,#$dd\n"
        "mov y,#$ee\n"
        "-\n"
        "psh y\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 11, 0xFFFE, 0xcc, 0xdd, 0xee, FLAGS_N);
    EXPECT_EQ(ram.getword(0xFFFF), 0xee);
}

static void test_opcode_psh_flags(const std::string &initcode, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        initcode + "\n"
        "-\n"
        "psh flags\n");

    // assert
    verifyRegisters(cpu, -1, 0xFFFE, -1, 0, 0, expectedFlags);
    EXPECT_EQ(ram.getword(0xFFFF), expectedFlags);
}


TEST(cpu_tests, opcode_psh_flags_variations)
{
    test_opcode_psh_flags("mov a,#0", FLAGS_Z);
    test_opcode_psh_flags("mov a,#1", FLAGS_NONE);
    test_opcode_psh_flags("mov a,#$80", FLAGS_N);
    test_opcode_psh_flags("mov a,#0\nsec", FLAGS_CZ);
}

