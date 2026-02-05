
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(adc_tests, adc_a_dir_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      adc a,$1234
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(adc_tests, adc_a_dir)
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
      mov a,#$05
      clc
      adc a,$1234
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x08, -1, -1, FLAGS_NONE);
}

TEST(adc_tests, adc_a_dir_with_carry)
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
      mov a,#$05
      sec
      adc a,$1234   
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x09, -1, -1, FLAGS_NONE);
}

TEST(adc_tests, adc_a_dir_carry_out)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x01);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$FF
      clc
      adc a,$1234   
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x00, -1, -1, FLAGS_CZ);
}

TEST(adc_tests, adc_a_dir_overflow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x01);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$7F
      clc
      adc a,$1234   
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x80, -1, -1, FLAGS_VN);
}

TEST(adc_tests, adc_a_dir_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x01);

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
      adc a,$1234  
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0x01, 0x0405, 0x0607, FLAGS_EC);
}
