

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(flag_tests, sec_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "sec\n"
   );

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(flag_tests, sec)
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
      "mov a,#0\n"
      "psh a\n"
      "pop f\n"
      "sec\n"
      "nop\n"     // sec combines final load with additional actions
   );

   // assert
   verifyRegisters(cpu, 0x1009, -1, -1, -1, -1, FLAGS_C);
}
