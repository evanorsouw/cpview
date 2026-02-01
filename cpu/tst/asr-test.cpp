
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, asr_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "asr a\n"
   );

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, asr_highbit_low)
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
      "asr a\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0x21, -1, -1, FLAGS_NONE);
}

TEST(shift_tests, asr_highbit_high)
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
      "mov a,#0x82\n"
      "asr a\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100C, -1, 0xC1, -1, -1, FLAGS_N);
}


TEST(shift_tests, asr_carry_out)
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
      "mov a,#0x81\n"
      "asr a\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100B, -1, 0xC0, -1, -1, FLAGS_CN);
}

