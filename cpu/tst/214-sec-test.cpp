
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(flag_tests, sec_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      sec
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(flag_tests, sec)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov a,#0
      psh a
      pop f
      sec
      nop
   )");  // sec combines final load with additional actions

   // assert
   verifyRegisters(cpu, 0x1009, -1, -1, -1, -1, FLAGS_C);
}

