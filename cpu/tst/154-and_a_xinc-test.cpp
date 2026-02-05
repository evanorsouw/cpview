
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(and_tests, and_a_xinc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      and a,[x+]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(and_tests, and_a_xinc)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#0b00111111
      and a,[x+]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0b00010101, 0x2001, -1, FLAGS_NONE);
}

TEST(and_tests, and_a_xinc_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#0b10101010
      and a,[x+]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x00, 0x2001, -1, FLAGS_Z);
}

TEST(and_tests, and_a_xinc_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0b11110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#$FF
      and a,[x+]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0xF0, 0x2001, -1, FLAGS_N);
}

TEST(and_tests, and_a_xinc_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0405, 0x0F);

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
      and a,[x+]
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0x0F, 0x0406, 0x0607, FLAGS_EVC);
}
