
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_x_dir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,$1234+y
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(mov_tests, mov_x_dir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x123, 0x56);
   ram.setword(0x1234+0x124, 0x78);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$123
      mov x,$1234+y
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, -1, 0x5678, 0x123, FLAGS_NONE);
}

TEST(mov_tests, mov_x_dir_y_zero)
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
      mov y,#$100
      mov x,$1234+y
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x0000, 0x100, FLAGS_Z);
}

TEST(mov_tests, mov_x_dir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x607, 0x56);
   ram.setword(0x1234+0x608, 0x78);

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
      mov x,$1234+y
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0xFF, 0x5678, 0x0607, FLAGS_EVCN);
}
