

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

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

TEST(mov_tests, mov_x_sp)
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
      "mov x,sp\n"
   );

   // assert
   verifyRegisters(cpu, 0x1004, 0x1234, -1, 0x1234, -1, -1);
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
   );

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0xFF, 0x0102, 0x0607, FLAGS_EVCNZ);
}
