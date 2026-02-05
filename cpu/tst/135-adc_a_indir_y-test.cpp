
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(adc_tests, adc_a_indir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      adc a,[$1234+y]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(adc_tests, adc_a_indir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234+$0010 = $1244 points to $2000
   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#$05
      clc
      adc a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 0x08, -1, 0x0010, FLAGS_NONE);
}

TEST(adc_tests, adc_a_indir_y_with_carry)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#$05
      sec
      adc a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 0x09, -1, 0x0010, FLAGS_NONE);
}

TEST(adc_tests, adc_a_indir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1000+$0607 = $1607 points to $2000
   ram.setword(0x1607, 0x20);
   ram.setword(0x1608, 0x00);
   ram.setword(0x2000, 0x01);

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
      adc a,[$1000+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0x01, 0x0405, 0x0607, FLAGS_EC);
}
