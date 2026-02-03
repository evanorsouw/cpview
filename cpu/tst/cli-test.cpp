
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(flag_tests, cli_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      cli
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(flag_tests, cli)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      sei
      mov a,#1
      cli
      nop
   )");  // cli being a 1-cycle instruction is only visible after an extra clock

   // assert
   verifyRegisters(cpu, 0x1005, -1, -1, -1, -1, FLAGS_NONE);
}

