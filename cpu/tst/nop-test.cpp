

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(other_tests, nop_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "nop\n"
   );

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(other_tests, nop_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov x,#$0102\n"
      "mov y,#$0304\n"
      "mov a,#$ff\n"
      "psh a\n"
      "mov a,#$06\n"
      "pop f\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x1010, 0x800, 0x06, 0x0102, 0x0304, FLAGS_EVCNZ);
}
