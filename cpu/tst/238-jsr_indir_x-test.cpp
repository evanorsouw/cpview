
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jsr_tests, jsr_indir_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   cpu.system().whenundefined(sim::undefinedbehavior::low);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $400
      .word $2003
      .org $1000
      jsr [$0400+x]
   )");

   // assert
   EXPECT_EQ(cycles, 7);
}

TEST(jsr_tests, jsr_indir_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $0502
      .word $2000
      .org $1000
      mov sp,#$0800
      mov x,#$0102
      jsr [$0400+x]
      mov a,#1
      .org $2000   
      nop
   )");

   // assert
   EXPECT_EQ(ram.getword(0x7FE), 0x10);
   EXPECT_EQ(ram.getword(0x7FF), 0x09);
   verifyRegisters(cpu, 0x2001, 0x7FE, 0, 0x102, -1, -1);
}

TEST(jsr_tests, jsr_indir_x_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $805
      .word $2000
      .org $1000
      mov sp,#$0102
      mov a,#$ff
      psh a
      mov a,#$03
      mov x,#$0405
      mov y,#$0607
      pop f
      jsr [$0400+x]
      .org $2000
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x2001, 0x0100, 0x03, 0x0405, 0x0607, FLAGS_EVCNZ);
}

