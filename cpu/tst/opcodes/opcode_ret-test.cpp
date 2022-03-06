
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_ret)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a,#9\n"
        "psh a\n"
        "mov a,#0\n"
        "psh a\n"
        "-\n"
        "ret\n"
        "mov a,#$aa\n"
		"mov x,#2");

    // assert
    EXPECT_EQ(cycles, 3 + cpu.getInstruction("mov x,#2").cycles());
    verifyRegisters(cpu, 11, 0xFFFF, 0, 2, 0, FLAGS_NONE);
}

