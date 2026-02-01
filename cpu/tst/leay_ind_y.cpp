

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(lea_tests, leay_ind_y_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "leay 1+y\n"
   );

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(lea_tests, leay_ind_y_nonzero)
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
      "mov y,#$1234\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "leay 1+y\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, -1, -1, -1, 0x1235, FLAGS_EVCN);
}

TEST(lea_tests, leay_ind_y_zero)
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
      "mov y,#1234\n"
      "mov a,#$00\n"
      "psh a\n"
      "pop f\n"
      "leay -1234+y\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, -1, -1, -1, 0x0000, FLAGS_Z);
}
