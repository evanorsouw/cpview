
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_mov_abs_ptr)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "-\n"
        "mov $1234, $5678\n");

    // assert
    EXPECT_EQ(cycles, 8);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 0, -1);
    EXPECT_EQ(ram.getword(0x1233), 0x00);
    EXPECT_EQ(ram.getword(0x1234), 0x56);
    EXPECT_EQ(ram.getword(0x1235), 0x78);
    EXPECT_EQ(ram.getword(0x1236), 0x00);
}

