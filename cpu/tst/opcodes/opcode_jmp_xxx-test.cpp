
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_jmp_abs)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "jmp $5\n"
        "mov x,#1\n"
        "mov a,#2\n");

    // assert
    EXPECT_EQ(cycles, 3 + cpu.getInstruction("mov a,#2").cycles());
    verifyRegisters(cpu, 7, 0xFFFF, 2, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_jmp_ind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1234, 0, 5);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "jmp ($1234)\n"
        "mov x,#1\n"
        "mov a,#2\n");

    // assert
    EXPECT_EQ(cycles, 5 + cpu.getInstruction("mov a,#2").cycles());
    verifyRegisters(cpu, 7, 0xFFFF, 2, 0, 0, FLAGS_NONE);
}
