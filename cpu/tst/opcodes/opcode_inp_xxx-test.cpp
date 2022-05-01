
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_inp_abs(int address, int expectedAddress)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1000, address>>8, address&0xFF);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        "inp $1000\n");

    // assert
    EXPECT_EQ(cycles, 8);
    verifyRegisters(cpu, 3, 0xFFFF, 0, 0, 0, FLAGS_NONE);
    EXPECT_EQ(ram.getword(0x1000), expectedAddress>>8);
    EXPECT_EQ(ram.getword(0x1001), expectedAddress&0xFF);
}

TEST(cpu_tests, opcode_inp_abs)
{
    test_opcode_inp_abs(0x0000, 0x0001);
    test_opcode_inp_abs(0x55FE, 0x55FF);
    test_opcode_inp_abs(0x55FF, 0x5600);
    test_opcode_inp_abs(0xFFFF, 0x0000);
}

static void test_opcode_inp_idx(int address, int expectedAddress)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1000+200, address >> 8, address & 0xFF);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov x,#200\n"
        "-\n"
        "inp $1000+x\n");

    // assert
    EXPECT_EQ(cycles, 8);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 200, 0, FLAGS_N);
    EXPECT_EQ(ram.getword(0x1000+200), expectedAddress >> 8);
    EXPECT_EQ(ram.getword(0x1001+200), expectedAddress & 0xFF);
}

TEST(cpu_tests, opcode_inp_idx)
{
    test_opcode_inp_idx(0x0000, 0x0001);
    test_opcode_inp_idx(0x55FE, 0x55FF);
    test_opcode_inp_idx(0x55FF, 0x5600);
    test_opcode_inp_idx(0xFFFF, 0x0000);
}

static void test_opcode_inp_idy(int address, int expectedAddress)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    ram.setword(0x1000 + 200, address >> 8, address & 0xFF);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov y,#200\n"
        "-\n"
        "inp $1000+y\n");

    // assert
    EXPECT_EQ(cycles, 8);
    verifyRegisters(cpu, 9, 0xFFFF, 0, 0, 200, FLAGS_N);
    EXPECT_EQ(ram.getword(0x1000 + 200), expectedAddress >> 8);
    EXPECT_EQ(ram.getword(0x1001 + 200), expectedAddress & 0xFF);
}

TEST(cpu_tests, opcode_inp_idy)
{
    test_opcode_inp_idy(0x0000, 0x0001);
    test_opcode_inp_idy(0x55FE, 0x55FF);
    test_opcode_inp_idy(0x55FF, 0x5600);
    test_opcode_inp_idy(0xFFFF, 0x0000);
}
