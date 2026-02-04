
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_y_indir_regy_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,[y]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(mov_tests, mov_y_indir_regy)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x12);
   ram.setword(0x2001, 0x34);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov y,[y]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, -1, -1, 0x1234, FLAGS_NONE);
}

TEST(mov_tests, mov_y_indir_regy_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x00);
   ram.setword(0x2001, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov y,[y]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, -1, -1, 0x0000, FLAGS_Z);
}

TEST(mov_tests, mov_y_indir_regy_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0607, 0x12);
   ram.setword(0x0608, 0x34);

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
      mov y,[y]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFF, 0x0405, 0x1234, FLAGS_EVCN);
}

