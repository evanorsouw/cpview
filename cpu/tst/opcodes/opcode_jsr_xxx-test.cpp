
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_jsr_abs)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "jsr 9\n"
        "mov x,#1\n"
        "mov a,#2\n");

    // assert
    EXPECT_EQ(cycles, 5 + cpu.getInstruction("mov a,#2").cycles());
    verifyRegisters(cpu, 11, 0xFFFD, 2, 0, 0, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0xFFFF), 0x07);
    EXPECT_EQ(ram.getword(0xFFFE), 0x00);
}

TEST(cpu_tests, opcode_jsr_ind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1234, 0, 9);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "jsr ($1234)\n"
        "mov x,#1\n"
        "mov a,#2\n");

    // assert
    EXPECT_EQ(cycles, 7 + cpu.getInstruction("mov a,#2").cycles());
    verifyRegisters(cpu, 11, 0xFFFD, 2, 0, 0, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0xFFFF), 0x07);
    EXPECT_EQ(ram.getword(0xFFFE), 0x00);
}
