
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
