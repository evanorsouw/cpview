

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(lea_tests, leax_ind_x_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "leax 1+x\n"
   );

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(lea_tests, leax_ind_x_nonzero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov x,#$1234\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "leax 1+x\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, -1, -1, 0x1235, -1, FLAGS_EVCN);
}

TEST(lea_tests, leax_ind_x_zero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov x,#1234\n"
      "mov a,#$00\n"
      "psh a\n"
      "pop f\n"
      "leax -1234+x\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, -1, -1, 0x0000, -1, FLAGS_Z);
}
