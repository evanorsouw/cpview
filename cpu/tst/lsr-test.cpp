
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, lsr_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      lsr a
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, lsr_no_cin)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#0x800
      mov a,#0x00
      psh a
      pop f
      mov a,#0x42
      lsr a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x21, -1, -1, FLAGS_NONE);
}

TEST(shift_tests, lsr_with_cin)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#0x800
      mov a,#0x00
      psh a
      pop f
      sec
      mov a,#0x42
      lsr a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100C, -1, 0xA1, -1, -1, FLAGS_N);
}


TEST(shift_tests, lsr_cout)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#0x800
      mov a,#0x00
      psh a
      pop f
      mov a,#0x01
      lsr a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x00, -1, -1, FLAGS_CZ);
}

