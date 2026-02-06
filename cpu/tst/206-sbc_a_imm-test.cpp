
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(sbc_tests, sbc_a_imm_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      sbc a,#0
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(sbc_tests, sbc_a_imm)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$10
      sec
      sbc a,#3
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x0D, -1, -1, FLAGS_C);
}

TEST(sbc_tests, sbc_a_imm_with_borrow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$10
      clc
      sbc a,#3
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x0C, -1, -1, FLAGS_C);
}

TEST(sbc_tests, sbc_a_imm_underflow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#100
      sec
      sbc a,#-110
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 210, -1, -1, FLAGS_VN);
}

TEST(sbc_tests, sbc_a_imm_zero_result)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$10
      sec
      sbc a,#$10
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x00, -1, -1, FLAGS_CZ);
}

TEST(sbc_tests, sbc_a_imm_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a,#$ff
      psh a
      pop f
      sbc a,#1
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFE, 0x0405, 0x0607, FLAGS_ECN);
}
