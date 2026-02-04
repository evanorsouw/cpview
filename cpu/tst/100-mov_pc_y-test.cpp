
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_pc_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [pc+0],y
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_pc_y_min_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$1234
      mov [pc-128],y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x1005 - 128 + 0), 0x12);
   EXPECT_EQ(ram.getword(0x1005 - 128 + 1), 0x34);
}

TEST(mov_tests, mov_pc_y_max_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$1234
      mov [pc+127],y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x1005 + 127 + 0), 0x12);
   EXPECT_EQ(ram.getword(0x1005 + 127 + 1), 0x34);
}

TEST(mov_tests, mov_pc_y_no_sideeffects)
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
      mov [pc+20],y
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}

