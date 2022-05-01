
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_or_imm(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n"
        "mov a,#" + std::to_string(v1) + "\n"
        "-\n"
        "or a,#" + std::to_string(v2));

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 8, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_or_imm)
{
    test_opcode_or_imm(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_imm(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_imm(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_imm(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_imm(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_imm(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_abs(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 9, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_or_abs)
{
    test_opcode_or_abs(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_abs(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_abs(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_abs(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_abs(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_abs(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_idx(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,1234+x");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_or_idx)
{
    test_opcode_or_idx(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_idx(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_idx(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_idx(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_idx(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_idx(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_idy(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,1234+y");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_or_idy)
{
    test_opcode_or_idy(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_idy(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_idy(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_idy(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_idy(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_idy(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_indidx(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,(1234)+x");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_or_indidx)
{
    test_opcode_or_indidx(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_indidx(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_indidx(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_indidx(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_indidx(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_indidx(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_indidy(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,(1234)+y");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_or_indidy)
{
    test_opcode_or_indidy(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_indidy(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_indidy(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_indidy(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_indidy(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_indidy(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_idxind(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,(1234+x)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_or_idxind)
{
    test_opcode_or_idxind(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_idxind(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_idxind(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_idxind(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_idxind(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_idxind(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}

static void test_opcode_or_idyind(uint8_t v1, uint8_t v2, int expectedValue, int expectedFlags)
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
        "or a,(1234+y)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 11, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_or_idyind)
{
    test_opcode_or_idyind(0b00000000, 0b00000000, 0b00000000, FLAGS_Z);
    test_opcode_or_idyind(0b00000000, 0b11111111, 0b11111111, FLAGS_N);
    test_opcode_or_idyind(0b11111111, 0b00000000, 0b11111111, FLAGS_N);
    test_opcode_or_idyind(0b11110000, 0b10101010, 0b11111010, FLAGS_N);
    test_opcode_or_idyind(0b00001111, 0b01010101, 0b01011111, FLAGS_NONE);
    test_opcode_or_idyind(0b10101010, 0b01010101, 0b11111111, FLAGS_N);
}
