
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(branch_tests, bvs_taken_cycles)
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
      mov a, #100
      adc a, #100
      bvs end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + mov_add_cycles);
}

TEST(branch_tests, bvs_not_taken_cycles)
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
      mov a,#1
      adc a,#2
      bvs end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2 + mov_add_cycles);
}

TEST(branch_tests, bvs_taken)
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
      adc a, #100
      bvs end
      mov a,#5
   end:
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 200, -1, -1, FLAGS_VN);
}

TEST(branch_tests, bvs_not_taken)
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
      adc a,#2
      bvs end
      mov a,#5
   end:  
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 5, -1, -1, FLAGS_NONE);
}

