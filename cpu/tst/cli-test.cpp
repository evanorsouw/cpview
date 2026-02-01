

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
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "cli\n"
   );

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(flag_tests, cli)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "sei\n"
      "mov a,#1\n"
      "cli\n"
      "nop\n"     // cli being a 1-cycle instruction is only visible after an extra clock
   );

   // assert
   verifyRegisters(cpu, 0x1005, -1, -1, -1, -1, FLAGS_NONE);
}
