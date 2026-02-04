
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(inc_tests, inc_dir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      inc $2000+y
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(inc_tests, inc_dir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2005, 0x41);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#5
      inc $2000+y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2005), 0x42);
   verifyRegisters(cpu, 0x1006, -1, -1, -1, -1, FLAGS_NONE);
}

TEST(inc_tests, inc_dir_y_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x200A, 0xFF);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#10
      inc $2000+y
   )");

   // assert - 0xFF + 1 = 0x00, sets Z flag
   EXPECT_EQ(ram.getword(0x200A), 0x00);
   verifyRegisters(cpu, 0x1006, -1, -1, -1, -1, FLAGS_Z);
}

TEST(inc_tests, inc_dir_y_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2010, 0x7F);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$10
      inc $2000+y
   )");

   // assert - 0x7F + 1 = 0x80, sets N flag
   EXPECT_EQ(ram.getword(0x2010), 0x80);
   verifyRegisters(cpu, 0x1006, -1, -1, -1, -1, FLAGS_N);
}

TEST(inc_tests, inc_dir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2607, 0x10);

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
      inc $2000+y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2607), 0x11);
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVC);
}
