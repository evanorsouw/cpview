
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_clc)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "sec\n"
        "-\n"
        "clc\n");

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 6, 0xFFFF, 0x00, 0x00, 0, FLAGS_NONE);
}
