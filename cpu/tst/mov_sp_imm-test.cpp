
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_sp_imm)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#0x89AB
   )");

   // assert
   EXPECT_EQ(cycles, 3);
   verifyRegisters(cpu, -1, 0x89AB, -1, -1, -1, -1);
}

TEST(mov_tests, mov_sp_imm_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0100
      mov x,#$0405
      mov y,#$0607
      mov a,#$FF
      psh a
      pop f
      mov sp,#$0102
   )");

   // assert
   verifyRegisters(cpu, 0x1010, -1, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}


