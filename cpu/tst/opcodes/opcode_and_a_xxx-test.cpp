
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_and_imm(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "-\n"
        "and a,#" + std::to_string(v2));

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 8, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_and_imm)
{
    test_opcode_and_imm(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_imm(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_imm(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_imm(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_imm(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_abs(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "-\n"
        "and a,1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 9, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_and_abs)
{
    test_opcode_and_abs(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_abs(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_abs(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_abs(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_abs(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_idx(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234+200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" 
        "mov a,#" + std::to_string(v1) + "\n"
        "mov x,#200\n"
        "-\n"
        "and a,1234+x");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_and_idx)
{
    test_opcode_and_idx(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_idx(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_idx(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_idx(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_idx(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_idy(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "mov y,#200\n"
        "-\n"
        "and a,1234+y");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_and_idy)
{
    test_opcode_and_idy(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_idy(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_idy(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_idy(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_idy(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_indidx(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324 + 200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "mov x,#200\n"
        "-\n"
        "and a,(1234)+x");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_and_indidx)
{
    test_opcode_and_indidx(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_indidx(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_indidx(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_indidx(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_indidx(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_indidy(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324 + 200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "mov y,#200\n"
        "-\n"
        "and a,(1234)+y");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_and_indidy)
{
    test_opcode_and_indidy(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_indidy(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_indidy(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_indidy(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_indidy(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_idxind(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234+200, 0x23, 0x24);
    ram.setword(0x2324, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "mov x,#200\n"
        "-\n"
        "and a,(1234+x)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_and_idxind)
{
    test_opcode_and_idxind(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_idxind(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_idxind(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_idxind(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_idxind(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}

static void test_opcode_and_idyind(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, 0x23, 0x24);
    ram.setword(0x2324, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "mov y,#200\n"
        "-\n"
        "and a,(1234+y)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_and_idyind)
{
    test_opcode_and_idyind(0b00000000, 0b11111111, 0b00000000, FLAGS_Z);
    test_opcode_and_idyind(0b11111111, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_and_idyind(0b11110000, 0b10101010, 0b10100000, FLAGS_N);
    test_opcode_and_idyind(0b00001111, 0b10101010, 0b00001010, FLAGS_NONE);
    test_opcode_and_idyind(0b11111111, 0b01010101, 0b01010101, FLAGS_NONE);
}
