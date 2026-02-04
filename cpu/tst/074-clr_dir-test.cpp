
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(clr_tests, clr_dir_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      clr $2000
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(clr_tests, clr_dir)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0xAB);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      clr $2000
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x00);
}

TEST(clr_tests, clr_dir_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0xAB);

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
      clr $2000
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x00);
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}

