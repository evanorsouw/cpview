
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(lea_tests, leax_pc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      leax [pc+0]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(lea_tests, leax_pc)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      leax [pc+10]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1003, -1, -1, 0x1002 + 10, -1, FLAGS_NONE);
}

TEST(lea_tests, leax_pc_no_sideeffects)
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
      leax [pc+10]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x100F + 10, 0x0607, FLAGS_EVCN);
}

