
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(branch_tests, bic_taken_cycles)
{
   // arrange
   sim::system sys;
   sim::input irq(sys, 1);
   auto cpu = createCPU(irq);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      bic end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(branch_tests, bic_not_taken_cycles)
{
   // arrange
   sim::system sys;
   sim::input irq(sys, 0);
   auto cpu = createCPU(irq);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      bic end
      end:
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(branch_tests, bic_taken)
{
   // arrange
   sim::system sys;
   sim::input irq(sys, 1);
   auto cpu = createCPU(irq);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#2
      bic end
      mov a,#5
   end:
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 2, -1, -1, FLAGS_NONE);
}

TEST(branch_tests, bic_not_taken)
{
   // arrange
   sim::system sys;
   sim::input irq(sys, 0);
   auto cpu = createCPU(irq);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov A,#2
      bic end
      mov a,#5
   end:
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 5, -1, -1, FLAGS_I);
}

