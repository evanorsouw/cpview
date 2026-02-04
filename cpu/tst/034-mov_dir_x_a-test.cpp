
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_dir_x_a_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov $2000+x,a
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_dir_x_a)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#5
      mov a,#$42
      mov $2000+x,a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2005), 0x42);
   verifyRegisters(cpu, 0x1008, -1, 0x42, 0x0005, -1, -1);
}

TEST(mov_tests, mov_dir_x_a_no_sideeffects)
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
      mov $2000+x,a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2405), 0xFF);
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}
