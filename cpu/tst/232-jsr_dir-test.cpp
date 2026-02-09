
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jsr_tests, jsr_direct_cycles)
{
   // arrange
   auto cpu = createCPU();
   cpu.system().whenundefined(sim::undefinedbehavior::low);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word go
      .org $0FFA
   go: jsr $1200
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(jsr_tests, jsr_direct)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int cycle_mov_sp_and_nop = 4;

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word start
      .org $0FFA
      start: mov sp,#$800
      jsr sub
      sub: nop
   )");

   // assert
   verifyRegisters(cpu, 0x1001, 0x7FE, -1, -1, -1, -1);
   EXPECT_EQ(ram.getword(0x7FF), 0x00);   // PCL
   EXPECT_EQ(ram.getword(0x7FE), 0x10);   // PCH
}

TEST(jsr_tests, jsr_direct_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word start
      .org $1000
      start: mov sp,#$0102
      mov x,#$0304
      mov y,#$0506
      mov a,#$ff
      psh a
      pop f
      jsr sub
      sub: nop
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0100, 0xFF, 0x0304, 0x0506, FLAGS_EVCNZ);
}

