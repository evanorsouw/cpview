
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(branch_tests, bmi_taken_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int mov_cycles = 2;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#-1
      bmi end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + mov_cycles);
}

TEST(branch_tests, bmi_not_taken_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int mov_cycles = 2;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#1
      bmi end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + mov_cycles);
}

TEST(branch_tests, bmi_taken)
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
      mov a,#-1
      bmi end
      mov a,#5
      end:
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0304, 0x0506, FLAGS_N);
}

TEST(branch_tests, bmi_not_taken)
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
      bmi end
      mov a,#5
      end:
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 5, 0x0304, 0x0506, FLAGS_NONE);
}

