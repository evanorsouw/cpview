
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_sp_offset_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   cpu.system().whenundefined(sim::undefinedbehavior::low);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [sp+0],y
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_sp_offset_y_min_offset)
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
      mov y,#$1234
      mov [sp+0],y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x800), 0x12);
   EXPECT_EQ(ram.getword(0x801), 0x34);
}

TEST(mov_tests, mov_sp_offset_y_max_offset)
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
      mov y,#$1234
      mov [sp+255],y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x8FF), 0x12);
   EXPECT_EQ(ram.getword(0x900), 0x34);
}

TEST(mov_tests, mov_sp_offset_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov x,#$0405
      mov y,#$0607
      mov a,#$ff
      psh a
      pop f
      mov [sp+4],y
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0800, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}

