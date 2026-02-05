
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(and_tests, and_a_ydec_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      and a,[-y]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(and_tests, and_a_ydec)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1FFF, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#0b00111111
      and a,[-y]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0b00010101, -1, 0x1FFF, FLAGS_NONE);
}

TEST(and_tests, and_a_ydec_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1FFF, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#0b10101010
      and a,[-y]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x00, -1, 0x1FFF, FLAGS_Z);
}

TEST(and_tests, and_a_ydec_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1FFF, 0b11110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#$FF
      and a,[-y]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0xF0, -1, 0x1FFF, FLAGS_N);
}

TEST(and_tests, and_a_ydec_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0606, 0x0F);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a,#0xFF
      psh a
      pop f
      and a,[-y]
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0x0F, 0x0405, 0x0606, FLAGS_EVC);
}
