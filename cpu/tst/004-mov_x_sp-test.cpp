
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_x_sp_cycles)
{
   // arrange
   auto cpu = createCPU();
   cpu.system().whenundefined(sim::undefinedbehavior::low);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,sp
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_x_sp_nonzero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$1234
      mov a,#$ff
      psh a
      pop f
      mov x,sp
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1009, 0x1234, -1, 0x1234, -1, FLAGS_EVCN);
}

TEST(mov_tests, mov_x_sp_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#800
      mov a,#$00
      psh a
      pop f
      mov sp,#0
      mov x,sp
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100C, 0x0000, -1, 0x0000, -1, FLAGS_Z);
}

TEST(mov_tests, mov_x_sp_no_sideeffects)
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
      mov x,sp
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFF, 0x0102, 0x0607, FLAGS_EVCN);
}
