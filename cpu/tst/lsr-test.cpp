
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, lsl_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "lsl a\n"
   );

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, lsl_no_cin)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#0x800\n"
      "mov a,#0x00\n"
      "psh a\n"
      "pop f\n"
      "mov a,#0x42\n"
      "lsl a\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x84, -1, -1, FLAGS_N);
}

TEST(shift_tests, lsl_with_cin)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#0x800\n"
      "mov a,#0x00\n"
      "psh a\n"
      "pop f\n"
      "sec\n"
      "mov a,#0x42\n"
      "lsl a\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100C, -1, 0x85, -1, -1, FLAGS_N);
}


TEST(shift_tests, lsl_cout)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#0x800\n"
      "mov a,#0x00\n"
      "psh a\n"
      "pop f\n"
      "mov a,#0x80\n"
      "lsl a\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x00, -1, -1, FLAGS_CZ);
}

