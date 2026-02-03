
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, lsl_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      lsl a
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, lsl_no_cin)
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
      lsl a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x84, -1, -1, FLAGS_N);
}

TEST(shift_tests, lsl_with_cin)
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
      lsl a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100C, -1, 0x85, -1, -1, FLAGS_N);
}


TEST(shift_tests, lsl_cout)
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
      mov a,#0x80
      lsl a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x00, -1, -1, FLAGS_CZ);
}

