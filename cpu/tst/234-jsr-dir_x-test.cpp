
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jsr_tests, jsr_dir_x_cycles)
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
      go: jsr $1200+x
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(jsr_tests, jsr_dir_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int cycle_mov_sp_and_nop = 4;

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word $1000
      .org $1000
      mov sp,#$800
      mov a,#0
      mov x, #0x0102
      jsr $2000+x
      mov A, #1
      .org $2102
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x2103, 0x7FE, 0x00, 0x0102, -1, -1);
   EXPECT_EQ(ram.getword(0x7FF), 0x0B);   // PCL
   EXPECT_EQ(ram.getword(0x7FE), 0x10);   // PCH
}

TEST(jsr_tests, jsr_dir_x_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word $1000
      .org $0504
      .word $1200
      .org $1000
      mov sp,#$0102
      mov x,#$0304
      mov y,#$0506
      mov a,#$ff
      psh a
      pop f
      jsr $1200+x
      .org $1504
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1505, 0x0100, 0xFF, 0x0304, 0x0506, FLAGS_EVCNZ);
}

