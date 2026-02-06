
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(or_tests, or_a_imm_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      or a,#$00
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(or_tests, or_a_imm)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$F0
      or a,#$0F
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0xFF, -1, -1, FLAGS_N);
}

TEST(or_tests, or_a_imm_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$00
      or a,#$00
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(or_tests, or_a_imm_set_bits)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$01
      or a,#$80
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x81, -1, -1, FLAGS_N);
}

TEST(or_tests, or_a_imm_no_sideeffects)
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
      mov a,#$FF
      psh a
      mov a,#$20
      pop f
      or a,#$03
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0x23, 0x0405, 0x0607, FLAGS_EVC);
}
