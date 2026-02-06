
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, ror_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      ror a
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, ror_carry_clear)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x43
      clc
      ror a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x21, -1, -1, FLAGS_C);
}

TEST(shift_tests, ror_carry_set)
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
      ror a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0xA1, -1, -1, FLAGS_N);
}


TEST(shift_tests, ror_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x01
      clc
      ror a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x00, -1, -1, FLAGS_CZ);
}

