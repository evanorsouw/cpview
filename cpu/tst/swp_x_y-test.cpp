

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(swp_tests, swp_x_y_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "swp x,y\n"
   );

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(swp_tests, swp_x_y)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov x,#$1122\n"
      "mov y,#$3344\n"
      "swp x,y\n"
   );

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x3344, 0x1122, -1);
}

TEST(swp_tests, swp_x_y_no_sideeffects)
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
      "mov x,#$1122\n"
      "mov y,#$3344\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "swp x,y\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, 0x800, 0xFF, 0x3344, 0x1122, FLAGS_EVCNZ);
}
