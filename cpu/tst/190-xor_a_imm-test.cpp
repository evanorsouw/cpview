
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(xor_tests, xor_a_imm_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      xor a,#$00
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(xor_tests, xor_a_imm)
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
      xor a,#$FF
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x0F, -1, -1, FLAGS_NONE);
}

TEST(xor_tests, xor_a_imm_same_value)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$55
      xor a,#$55
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(xor_tests, xor_a_imm_toggle_bits)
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
      xor a,#$80
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x80, -1, -1, FLAGS_N);
}

TEST(xor_tests, xor_a_imm_no_sideeffects)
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
      xor a,#$FE
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x01, 0x0405, 0x0607, FLAGS_EVC);
}
