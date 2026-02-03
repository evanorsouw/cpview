
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_yinc_a_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [y+],a
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_yinc_a)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#$42
      mov [y+],a
   )");

   // assert - Y incremented after write
   EXPECT_EQ(ram.getword(0x2000), 0x42);
   verifyRegisters(cpu, 0x1006, -1, 0x42, -1, 0x2001, -1);
}

TEST(mov_tests, mov_yinc_a_wrap)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$FFFF
      mov a,#$42
      mov [y+],a
   )");

   // assert - Y wraps to 0
   EXPECT_EQ(ram.getword(0xFFFF), 0x42);
   verifyRegisters(cpu, 0x1006, -1, 0x42, -1, 0x0000, -1);
}

TEST(mov_tests, mov_yinc_a_no_sideeffects)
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
      mov y,#$2000
      mov a,#$ff
      psh a
      pop f
      mov [y+],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0xFF);
   verifyRegisters(cpu, 0x100e, 0x0102, 0xFF, 0x0405, 0x2001, FLAGS_EVCNZ);
}
