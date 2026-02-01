

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_sp_imm)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#0x89AB\n"
   );

   // assert
   EXPECT_EQ(cycles, 3);
   verifyRegisters(cpu, -1, 0x89AB, -1, -1, -1, -1);
}

TEST(mov_tests, mov_sp_imm_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$0100\n"
      "mov x,#$0405\n"
      "mov y,#$0607\n"
      "mov a,#$FF\n"
      "psh a\n"
      "pop f\n"
      "mov sp,#$0102\n"
   );

   // assert
   verifyRegisters(cpu, 0x1010, -1, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}


