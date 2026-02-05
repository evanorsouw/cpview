
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(or_tests, or_a_xdec_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      or a,[-x]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(or_tests, or_a_xdec)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1FFF, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#0b00110000
      or a,[-x]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0b00111111, 0x1FFF, -1, FLAGS_NONE);
}

TEST(or_tests, or_a_xdec_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1FFF, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#0x00
      or a,[-x]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x00, 0x1FFF, -1, FLAGS_Z);
}

TEST(or_tests, or_a_xdec_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1FFF, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$2000
      mov a,#0b10000000
      or a,[-x]
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0b10001111, 0x1FFF, -1, FLAGS_N);
}

TEST(or_tests, or_a_xdec_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0404, 0x0F);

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
      or a,[-x]
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0xFF, 0x0404, 0x0607, FLAGS_EVCN);
}
