
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_rti)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "mov a,#23\n" // pcl
        "psh a\n"
        "mov a,#0\n" // pch
        "psh a\n"
        "mov a,#3\n" // a
        "psh a\n"
        "mov a,#2\n" // x
        "psh a\n"
        "mov a,#1\n" // y
        "psh a\n"
        "mov a,#7\n" // flags
        "psh a\n"
        "mov a,#0\n"
        "-\n"
        "rti\n"
        "mov a,#$aa\n"
		"nop");

    // assert
    EXPECT_EQ(cycles, 7 + cpu.getInstruction("nop").cycles());
    verifyRegisters(cpu, 24, 0xFFFF, 3, 2, 1, FLAGS_CZN);
}

