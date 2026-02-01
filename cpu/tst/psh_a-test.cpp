

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(psh_tests, psh_a_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "psh a\n"
   );

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(psh_tests, psh_a)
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
      "mov a,#$A3\n"
      "psh a\n"
   );

   // assert
   ASSERT_EQ(ram.getword(0x7FF), 0xA3);
}

TEST(psh_tests, psh_a_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$0102\n"
      "mov x,#$0405\n"
      "mov y,#$0607\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "psh a\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, 0x0101, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}


