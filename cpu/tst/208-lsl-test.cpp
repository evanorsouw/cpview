
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, lsl_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      lsl a
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, lsl_carry_clear)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0xC2
      clc
      lsl a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x84, -1, -1, FLAGS_CN);
}

TEST(shift_tests, lsl_carry_set)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x42
      sec
      lsl a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x84, -1, -1, FLAGS_N);
}


TEST(shift_tests, lsl_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x80
      lsl a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, -1, -1, FLAGS_CZ);
}

