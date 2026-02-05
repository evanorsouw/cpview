
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(adc_tests, adc_a_indir_regy_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      adc a,[y]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(adc_tests, adc_a_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$1234
      mov a,#$05
      clc
      adc a,[y]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 0x08, -1, 0x1234, FLAGS_NONE);
}

TEST(adc_tests, adc_a_indir_regy_with_carry)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$1234
      mov a,#$05
      sec
      adc a,[y]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 0x09, -1, 0x1234, FLAGS_NONE);
}

TEST(adc_tests, adc_a_indir_regy_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0607, 0x01);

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
      adc a,[y]
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0x01, 0x0405, 0x0607, FLAGS_EC);
}
