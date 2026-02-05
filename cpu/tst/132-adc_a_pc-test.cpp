
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(adc_tests, adc_a_pc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      adc a,[pc+0x20]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(adc_tests, adc_a_pc)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // mov a,#$05 at 0x1000 (2 bytes), clc at 0x1002 (1 byte),
   // adc a,[pc+0x20] at 0x1003 (2 bytes), PC after offset read = 0x1005
   // effective address = 0x1005 + 0x20 = 0x1025
   ram.setword(0x1025, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$05
      clc
      adc a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x08, -1, -1, FLAGS_NONE);
}

TEST(adc_tests, adc_a_pc_with_carry)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1025, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$05
      sec
      adc a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x09, -1, -1, FLAGS_NONE);
}

TEST(adc_tests, adc_a_pc_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // preamble ends at 0x100D, adc a,[pc+0x20] at 0x100D (2 bytes)
   // PC after offset read = 0x100F, effective address = 0x100F + 0x20 = 0x102F
   ram.setword(0x102F, 0x01);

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
      adc a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x01, 0x0405, 0x0607, FLAGS_EC);
}
