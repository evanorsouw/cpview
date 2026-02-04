
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_sp_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,x
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_sp_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$1234
      mov sp,x
   )");

   // assert
   verifyRegisters(cpu, 0x1004, 0x1234, -1, 0x1234, -1, -1);
}

TEST(mov_tests, mov_sp_x_no_sideeffects)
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
      mov sp,x
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0405, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}
