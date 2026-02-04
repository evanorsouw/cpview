
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_indir_regy_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [y],x
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(mov_tests, mov_indir_regy_x)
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
      mov y,#$2000
      mov [y],x
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x12);
   EXPECT_EQ(ram.getword(0x2001), 0x34);
}

TEST(mov_tests, mov_indir_regy_x_no_sideeffects)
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
      mov y,#$2000
      mov a,#$ff
      psh a
      pop f
      mov [y],x
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x04);
   EXPECT_EQ(ram.getword(0x2001), 0x05);
   verifyRegisters(cpu, 0x100E, 0x0102, 0xFF, 0x0405, 0x2000, FLAGS_EVCNZ);
}

