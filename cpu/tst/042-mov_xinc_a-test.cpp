
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_xinc_a_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [x+],a
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_xinc_a)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#$42
      mov [x+],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x42);
   verifyRegisters(cpu, 0x1006, -1, 0x42, 0x2001, -1, -1);
}

TEST(mov_tests, mov_xinc_a_wrap)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$FFFF
      mov a,#$42
      mov [x+],a
   )");

   // assert 
   EXPECT_EQ(ram.getword(0xFFFF), 0x42);
   verifyRegisters(cpu, 0x1006, -1, 0x42, 0x0000, -1, -1);
}

TEST(mov_tests, mov_xinc_a_no_sideeffects)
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
      mov x,#$2000
      mov y,#$0607
      mov a,#$ff
      psh a
      pop f
      mov [x+],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0xFF);
   verifyRegisters(cpu, 0x100e, 0x0102, 0xFF, 0x2001, 0x0607, FLAGS_EVCNZ);
}
