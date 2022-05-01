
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
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov x,#2\n"
        "mov y,#1\n"
        // pc = size of all instructions in this string
        "mov a,#22\n" // pcl
        "psh a\n"
        "mov a,#0\n" // pch
        "psh a\n"
        "mov a,#7\n" // flags
        "psh a\n"
        "mov a,#3\n"
        "-\n"
        "rti\n"
        "mov a,#$aa\n");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 22, 0xFFFF, 3, 2, 1, FLAGS_CZN);
}

