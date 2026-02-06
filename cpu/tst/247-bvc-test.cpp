
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(branch_tests, bvc_taken_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int mov_add_cycles = 4;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a, #1
      adc a, #1
      bvc end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + mov_add_cycles);
}

TEST(branch_tests, bvc_not_taken_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int mov_add_cycles = 4;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#100
      adc a,#100
      bvc end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + mov_add_cycles);
}

TEST(branch_tests, bvc_taken)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#1
      adc a, #1
      bvc end
      mov a,#5
   end:
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 2, -1, -1, FLAGS_NONE);
}

TEST(branch_tests, bvc_not_taken)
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
      adc a,#100
      bvc end
      mov a,#5
   end:
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 5, -1, -1, FLAGS_V);
}

