
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_jir_abs)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act

    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov x, #1\n"
        "mov y, #50\n"
        "mov a, #200\n"
        "-\n"
        "jir 15\n"
        "mov a,#0\n");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 15, 0xFFFC, 200, 1, 50, FLAGS_N);
    EXPECT_EQ(ram.getword(0xFFFF), 0x0d);
    EXPECT_EQ(ram.getword(0xFFFE), 0x00);
    EXPECT_EQ(ram.getword(0xFFFD), FLAGS_N);
}
