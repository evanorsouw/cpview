

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(pop_tests, pop_f_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "pop f\n"
   );

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(pop_tests, pop_f)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, FLAGS_VZ);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7FF\n"
      "pop f\n"
   );

   // assert
   verifyRegisters(cpu, 0x1004, 0x800, -1, -1, -1, FLAGS_VZ);
}

TEST(pop_tests, pop_f_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, FLAGS_EN);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7ff\n"
      "mov a,#$01\n"
      "mov x,#$0405\n"
      "mov y,#$0607\n"
      "pop f\n"
   );

   // assert
   verifyRegisters(cpu, 0x100C, 0x800, 0x01, 0x0405, 0x0607, FLAGS_EN);
}


