

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_x_sp_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov x,sp\n"
   );

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_x_sp_nonzero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$1234\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "mov x,sp\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x1009, 0x1234, -1, 0x1234, -1, FLAGS_EVCN);
}

TEST(mov_tests, mov_x_sp_zero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#800\n"
      "mov a,#$00\n"
      "psh a\n"
      "pop f\n"
      "mov sp,#0\n"
      "mov x,sp\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100C, 0x0000, -1, 0x0000, -1, FLAGS_Z);
}

TEST(mov_tests, mov_x_sp_no_sideeffects)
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
      "mov x,sp\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFF, 0x0102, 0x0607, FLAGS_EVCN);
}
