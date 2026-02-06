
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(and_tests, and_a_imm_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      and a,#$FF
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(and_tests, and_a_imm)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$F8
      and a,#$34
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x30, -1, -1, FLAGS_NONE);
}

TEST(and_tests, and_a_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#$AB
      and a,#$F0
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0xA0, -1, -1, FLAGS_N);
}

TEST(and_tests, and_a_imm_zero)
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
      and a,#$AA
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(and_tests, and_a_imm_no_sideeffects)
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
      and a,#$0F
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x0F, 0x0405, 0x0607, FLAGS_EVC);
}
