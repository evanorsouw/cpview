
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(tas_tests, tas_x_a_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int clc_cycles = 1;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      tas [x],A
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(tas_tests, tas_x_a_bit_not_set)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int clc_cycles = 1;

   ram.setword(0x1200, 0xFE);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov X,#0x1200
      mov A,#0x01
      tas [x],A
   )");

   // assert
   EXPECT_EQ(ram.getword(0x1200), 0xFF);
   verifyRegisters(cpu, 0x1006, -1, 0x01, -1, -1, FLAGS_Z);
}

TEST(tas_tests, tas_x_a_bit_set)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int clc_cycles = 1;

   ram.setword(0x1200, 0x01);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov X,#0x1200
      mov A,#0x01
      tas [x],A
   )");

   // assert
   EXPECT_EQ(ram.getword(0x1200), 0x01);
   verifyRegisters(cpu, 0x1006, -1, 0x01, -1, -1, FLAGS_NONE);
}


TEST(tas_tests, tas_x_a_no_side_effects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int clc_cycles = 1;

   ram.setword(0x0405, 0x01);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a,#$3f
      psh a
      pop f
      tas [x],A
   )");

   // assert
   verifyRegisters(cpu, 0x100E, -1, 0x3F, -1, -1, FLAGS_EVCN);
}

