
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_y_sp_offset_cycles)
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
      mov y,[sp+0]
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_y_sp_offset_min_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x800, 0x56);
   ram.setword(0x801, 0x78);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov y,[sp+0]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1006, 0x800, -1, -1, 0x5678, FLAGS_NONE);
}

TEST(mov_tests, mov_y_sp_offset_max_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x800+255+0, 0x56);
   ram.setword(0x800+255+1, 0x78);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov y,[sp+255]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1006, 0x800, -1, -1, 0x5678, FLAGS_NONE);
}

TEST(mov_tests, mov_y_sp_offset_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x804, 0x00);
   ram.setword(0x805, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov y,[sp+4]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1006, 0x800, -1, -1, 0x0000, FLAGS_Z);
}

TEST(mov_tests, mov_y_sp_offset_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x106, 0x56);
   ram.setword(0x107, 0x78);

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
      mov y,[sp+4]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x5678, FLAGS_EVCN);
}

