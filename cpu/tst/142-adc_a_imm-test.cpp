
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(adc_tests, adc_a_imm_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      adc a,#1
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(adc_tests, adc_a_imm)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$05
      clc
      adc a,#3
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x08, -1, -1, FLAGS_NONE);
}

TEST(adc_tests, adc_a_imm_with_carry)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$05
      sec
      adc a,#3
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x09, -1, -1, FLAGS_NONE);
}

TEST(adc_tests, adc_a_imm_no_sideeffects)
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
      adc a,#1
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x01, 0x0405, 0x0607, FLAGS_EC);
}
