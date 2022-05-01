
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_mov_abs_y)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y, #23\n"
        "-\n"
        "mov 1234,y");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 23, FLAGS_NONE);
    EXPECT_EQ(ram.getword(1234), 23);
}

TEST(cpu_tests, opcode_mov_ind_y)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y,#23\n"
        "-\n"
        "mov (1234), y");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 23, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0x2324), 23);
}
