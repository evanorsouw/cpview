
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(other_tests, nop_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      nop
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(other_tests, nop_no_sideeffects)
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
      mov x,#$0102
      mov y,#$0304
      mov a,#$ff
      psh a
      mov a,#$06
      pop f
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x800, 0x06, 0x0102, 0x0304, FLAGS_EVCNZ);
}

