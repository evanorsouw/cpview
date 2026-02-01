
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(branch_tests, bcs_taken_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int sec_cycles = 1;

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "sec\n"
      "bcs end\n"
      "end:"
   );

   // assert
   EXPECT_EQ(cycles, 2 + sec_cycles);
}

TEST(branch_tests, bcs_not_taken_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int clc_cycles = 1;

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "clc\n"
      "bcs end\n"
      "end:"
   );

   // assert
   EXPECT_EQ(cycles, 2 + clc_cycles);
}

TEST(branch_tests, bcs_taken)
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
      "mov x,#$0304\n"
      "mov y,#$0506\n"
      "mov a,#$00\n"
      "sec\n"
      "bcs end\n"
      "mov a,#5\n"
      "end:"
   );

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0, 0x0304, 0x0506, FLAGS_CZ);
}

TEST(branch_tests, bcs_not_taken)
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
      "mov x,#$0304\n"
      "mov y,#$0506\n"
      "mov a,#1\n"
      "clc\n"
      "bcs end\n"
      "mov a,#5\n"
      "end:"
   );

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 5, 0x0304, 0x0506, FLAGS_NONE);
}
