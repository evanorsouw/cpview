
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
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "jmp $9\n"
        "mov x,#1\n");

    // assert
    EXPECT_EQ(cycles, 3);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 0, FLAGS_NONE);
}

TEST(cpu_tests, opcode_jmp_ind)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1234, 0, 9);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "jmp ($1234)\n"
        "mov x,#1\n");

    // assert
    EXPECT_EQ(cycles, 5);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 0, FLAGS_NONE);
}
