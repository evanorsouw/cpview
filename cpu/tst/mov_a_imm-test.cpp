

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_imm)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,#0x12\n"
   );

   // assert
   EXPECT_EQ(cycles, 2);
   verifyRegisters(cpu, -1, -1, 0x12, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_imm_zero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,#0x00\n"
   );

   // assert
   verifyRegisters(cpu, -1, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_imm_negative)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,#0x80\n"
   );

   // assert
   verifyRegisters(cpu, -1, -1, 0x80, -1, -1, FLAGS_N);
}

TEST(mov_tests, mov_a_imm__no_sideeffects)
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
      "mov a,#12\n"
   );

   // assert
   verifyRegisters(cpu, 0x100B, 0x0102, -1, 0x0405, 0x0607, FLAGS_NONE);
}


