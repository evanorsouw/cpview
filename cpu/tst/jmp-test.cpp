

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jmp_tests, jmp_direct)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "jmp $1005\n"
      "mov a,#1\n"  // if A is not set, then jump is ok
   );

   // assert
   EXPECT_EQ(cycles, 3);
   verifyRegisters(cpu, 0x1005, -1, 0, -1, -1, -1);
}

TEST(jmp_tests, jmp_direct_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$0102\n"
      "mov a,#$ff\n"
      "psh a\n"
      "mov a,#$03\n"
      "mov x,#$0405\n"
      "mov y,#$0607\n"
      "pop f\n"
      "jmp $1012"
   );

   // assert
   verifyRegisters(cpu, -1, 0x0102, 0x03, 0x0405, 0x0607, FLAGS_EVCNZ);
}
