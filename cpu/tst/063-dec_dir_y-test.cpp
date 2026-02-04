
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(dec_tests, dec_dir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      dec $2000+y
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(dec_tests, dec_dir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2005, 0x43);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#5
      dec $2000+y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2005), 0x42);
   verifyRegisters(cpu, 0x1006, -1, -1, -1, -1, FLAGS_NONE);
}

TEST(dec_tests, dec_dir_y_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x200A, 0x01);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#10
      dec $2000+y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x200A), 0x00);
   verifyRegisters(cpu, 0x1006, -1, -1, -1, -1, FLAGS_Z);
}

TEST(dec_tests, dec_dir_y_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2010, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$10
      dec $2000+y
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2010), 0xFF);
   verifyRegisters(cpu, 0x1006, -1, -1, -1, -1, FLAGS_N);
}

TEST(dec_tests, dec_dir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2607, 0x12);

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
      dec $2000+y
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVC);
}
