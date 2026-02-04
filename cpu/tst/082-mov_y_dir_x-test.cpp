
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_y_dir_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,$1234+x
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(mov_tests, mov_y_dir_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x100, 0x56);
   ram.setword(0x1234+0x101, 0x78);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$100
      mov y,$1234+x
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x100, 0x5678, FLAGS_NONE);
}

TEST(mov_tests, mov_y_dir_x_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x100, 0x00);
   ram.setword(0x1234+0x101, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$100
      mov y,$1234+x
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x100, 0x0000, FLAGS_Z);
}

TEST(mov_tests, mov_y_dir_x_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x405, 0x56);
   ram.setword(0x1234+0x406, 0x78);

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
      mov y,$1234+x
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0xFF, 0x0405, 0x5678, FLAGS_EVCN);
}

