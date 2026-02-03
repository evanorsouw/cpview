
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_decx_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[-x]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_a_decx)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pre-decrement: X becomes 0x1233, then read from 0x1233
   ram.setword(0x1233, 0x12);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$1234
      mov a,[-x]
   )");

   // assert - X decremented before read
   verifyRegisters(cpu, 0x1004, -1, 0x12, 0x1233, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_decx_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0xEFFF, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#0xF000
      mov a,[-x]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, 0xEFFF, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_decx_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x89AA, 0x9F);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$89AB
      mov a,[-x]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x9F, 0x89AA, -1, FLAGS_N);
}

TEST(mov_tests, mov_a_decx_wrap)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1042
      .org $1042
      mov x,#$0000
      mov a,[-x]
   )");

   // assert - X wraps around to 0xFFFF
   verifyRegisters(cpu, 0x1046, -1, 0x42, 0xFFFF, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_decx_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0404, 0x23);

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
      mov a,[-x]
   )");

   // assert - X decremented, Y and SP unchanged
   verifyRegisters(cpu, 0x100e, 0x0102, -1, 0x0404, 0x0607, FLAGS_EVC);
}
