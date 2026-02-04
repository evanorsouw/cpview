
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_x_indir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,[$2000+y]
   )");

   // assert
   EXPECT_EQ(cycles, 7);
}

TEST(mov_tests, mov_x_indir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // Set pointer at $2000+$100=$2100 to point to $3000
   ram.setword(0x2100, 0x30);
   ram.setword(0x2101, 0x00);
   // Set value at $3000
   ram.setword(0x3000, 0x12);
   ram.setword(0x3001, 0x34);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$100
      mov x,[$2000+y]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x1234, 0x100, FLAGS_NONE);
}

TEST(mov_tests, mov_x_indir_y_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // Set pointer at $2000+$200=$2200 to point to $3000
   ram.setword(0x2200, 0x30);
   ram.setword(0x2201, 0x00);
   // Set value at $3000 to 0
   ram.setword(0x3000, 0x00);
   ram.setword(0x3001, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$200
      mov x,[$2000+y]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x0000, 0x200, FLAGS_Z);
}

TEST(mov_tests, mov_x_indir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // Set pointer at $2000+$607=$2607 to point to $3000
   ram.setword(0x2607, 0x30);
   ram.setword(0x2608, 0x00);
   // Set value at $3000
   ram.setword(0x3000, 0x12);
   ram.setword(0x3001, 0x34);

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
      mov x,[$2000+y]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0xFF, 0x1234, 0x0607, FLAGS_EVCN);
}
