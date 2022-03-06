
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
        "mov x, #1\n"
        "mov y, #50\n"
        "mov a, #200\n"
        "-\n"
        "jir 11\n"
        "mov a,#0\n"
		"nop");

    // assert
    EXPECT_EQ(cycles, 9 + cpu.getInstruction("nop").cycles());
    verifyRegisters(cpu, 12, 0xFFF9, 200, 1, 50, FLAGS_N);
    EXPECT_EQ(ram.getword(0xFFFF), 0x00);
    EXPECT_EQ(ram.getword(0xFFFE), 0x09);
    EXPECT_EQ(ram.getword(0xFFFD), 200);
    EXPECT_EQ(ram.getword(0xFFFC), 1);
    EXPECT_EQ(ram.getword(0xFFFB), 50);
    EXPECT_EQ(ram.getword(0xFFFA), FLAGS_N);
}
