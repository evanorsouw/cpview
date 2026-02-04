
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_imm)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x12
   )");

   // assert
   EXPECT_EQ(cycles, 2);
   verifyRegisters(cpu, -1, -1, 0x12, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_imm_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x00
   )");

   // assert
   verifyRegisters(cpu, -1, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_imm_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x80
   )");

   // assert
   verifyRegisters(cpu, -1, -1, 0x80, -1, -1, FLAGS_N);
}

TEST(mov_tests, mov_a_imm__no_sideeffects)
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
      mov a,#12
   )");

   // assert
   verifyRegisters(cpu, 0x100B, 0x0102, -1, 0x0405, 0x0607, FLAGS_NONE);
}


