
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(psh_tests, psh_f_cycles)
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
      psh f
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(psh_tests, psh_f)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov a,#$ff
      sei
      psh f
   )");

   // assert
   ASSERT_EQ(ram.getword(0x7FF), FLAGS_EN);
}

TEST(psh_tests, psh_f_no_sideeffects)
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
      mov a,#0
      sei
      psh f
   )");

   // assert
   verifyRegisters(cpu, 0x100D, 0x0101, 0x00, 0x0405, 0x0607, FLAGS_EZ);
}


