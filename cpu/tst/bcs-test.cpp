
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(branch_tests, bcs_taken_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int sec_cycles = 1;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      sec
      bcs end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + sec_cycles);
}

TEST(branch_tests, bcs_not_taken_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int clc_cycles = 1;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      clc
      bcs end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + clc_cycles);
}

TEST(branch_tests, bcs_taken)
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
      mov x,#$0304
      mov y,#$0506
      mov a,#$00
      sec
      bcs end
      mov a,#5
      end:
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0, 0x0304, 0x0506, FLAGS_CZ);
}

TEST(branch_tests, bcs_not_taken)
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
      mov x,#$0304
      mov y,#$0506
      mov a,#1
      clc
      bcs end
      mov a,#5
      end:
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 5, 0x0304, 0x0506, FLAGS_NONE);
}

