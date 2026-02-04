
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jmp_tests, ret_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   const int cycles_mov_sp = 3;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org 0x07FE
      .word 0x1004
      .org $1000
      mov sp,#$7FE
      ret
   )");

   // assert
   EXPECT_EQ(cycles, 3 + cycles_mov_sp);
}

TEST(jmp_tests, ret)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org 0x07FE
      .word 0x1004
      .org $1000
      mov sp,#$7FE
      ret
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, -1, -1, -1, -1);
}

TEST(jmp_tests, ret_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org 0x07FE
      .word 0x100E
      .org $1000
      mov sp,#$7FE
      mov x,#$0102
      mov y,#$0304
      mov a,#$ff
      psh a
      pop f
      ret
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x800, 0xFF, 0x0102, 0x0304, FLAGS_EVCNZ);
}

