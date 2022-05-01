
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

static void test_opcode_adc_imm(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "-\n"
        "adc a,#" + std::to_string(v2));

    // assert
    EXPECT_EQ(cycles, 2);
    verifyRegisters(cpu, 9, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_adc_imm)
{
    test_opcode_adc_imm(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_imm(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_imm(25, 33, 1, 59, FLAGS_NONE);
    test_opcode_adc_imm(200, 200, 1, 145, FLAGS_CN);
}

static void test_opcode_adc_abs(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "-\n"
        "adc a,1234");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 10, 0xFFFF, expectedValue, 0, 0, expectedFlags);
}

TEST(cpu_tests, opcode_adc_abs)
{
    test_opcode_adc_abs(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_abs(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_abs(25, 33, 1, 59, FLAGS_NONE);
}

static void test_opcode_adc_idx(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234+200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "mov x,#200\n"
        "-\n"
        "adc a,1234+x");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 12, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_adc_idx)
{
    test_opcode_adc_idx(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_idx(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_idx(25, 33, 1, 59, FLAGS_NONE);
}

static void test_opcode_adc_idy(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "mov y,#200\n"
        "-\n"
        "adc a,1234+y");

    // assert
    EXPECT_EQ(cycles, 4);
    verifyRegisters(cpu, 12, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_adc_idy)
{
    test_opcode_adc_idy(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_idy(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_idy(25, 33, 1, 59, FLAGS_NONE);
}

static void test_opcode_adc_indidx(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324 + 200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "mov x,#200\n"
        "-\n"
        "adc a,(1234)+x");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 12, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_adc_indidx)
{
    test_opcode_adc_indidx(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_indidx(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_indidx(25, 33, 1, 59, FLAGS_NONE);
}

static void test_opcode_adc_indidy(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234, 0x23, 0x24);
    ram.setword(0x2324 + 200, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "mov y,#200\n"
        "-\n"
        "adc a,(1234)+y");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 12, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_adc_indidy)
{
    test_opcode_adc_indidy(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_indidy(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_indidy(25, 33, 1, 59, FLAGS_NONE);
}

static void test_opcode_adc_idxind(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234+200, 0x23, 0x24);
    ram.setword(0x2324, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "mov x,#200\n"
        "-\n"
        "adc a,(1234+x)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 12, 0xFFFF, expectedValue, 200, 0, expectedFlags);
}

TEST(cpu_tests, opcode_adc_idxind)
{
    test_opcode_adc_idxind(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_idxind(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_idxind(25, 33, 1, 59, FLAGS_NONE);
}

static void test_opcode_adc_idyind(uint8_t v1, uint8_t v2, int carryin, int expectedValue, int expectedFlags)
{
    // arrange
    auto cpu = createCPU();
    sim::memory ram(cpu.getsystem(), 16, 8);
    ram.setword(1234 + 200, 0x23, 0x24);
    ram.setword(0x2324, v2);

    // act
    auto cycles = executeTillEnd(cpu, ram,
        ".byte 0\n.byte 4\n.byte 0\n.byte 4\n" +
        std::string(carryin ? "sec\n" : "clc\n") +
        "mov a,#" + std::to_string(v1) + "\n"
        "mov y,#200\n"
        "-\n"
        "adc a,(1234+y)");

    // assert
    EXPECT_EQ(cycles, 6);
    verifyRegisters(cpu, 12, 0xFFFF, expectedValue, 0, 200, expectedFlags);
}

TEST(cpu_tests, opcode_adc_idyind)
{
    test_opcode_adc_idyind(25, 33, 0, 58, FLAGS_NONE);
    test_opcode_adc_idyind(225, 33, 0, 2, FLAGS_C);
    test_opcode_adc_idyind(25, 33, 1, 59, FLAGS_NONE);
}
