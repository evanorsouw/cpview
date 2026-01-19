

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

using namespace cpview;

TEST(flag_tests, sei_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "sei\n"
   );

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(flag_tests, sei)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,#1\n"
      "sei\n"
      "nop\n"     // sei being a 1-cycle instruction is only visible after an extra clock
   );

   // assert
   verifyRegisters(cpu, 0x1004, -1, -1, -1, -1, FLAGS_E);
}
