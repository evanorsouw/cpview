
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(pop_tests, pop_a_cycles)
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
      pop a
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(pop_tests, pop_a_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, 0xA3);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$7FF
      pop a
   )");

   // assert
   verifyRegisters(cpu, 0x1004, 0x800, 0xA3, -1, -1, FLAGS_N);
}

TEST(pop_tests, pop_a_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$7FF
      pop a
   )");

   // assert
   verifyRegisters(cpu, 0x1004, 0x800, 0x00, -1, -1, FLAGS_Z);
}

TEST(pop_tests, pop_a_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x101, 0x42);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0101
      mov x,#$0405
      mov y,#$0607
      mov a,#$ff
      psh a
      pop f
      pop a
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0x42, 0x0405, 0x0607, FLAGS_EVC);
}

