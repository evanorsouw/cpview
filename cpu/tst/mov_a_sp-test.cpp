

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_sp_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,sp+23\n"
   );

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_a_sp)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x8F0, 0x23);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov a,sp+0xF0\n"
   );

   // assert
   verifyRegisters(cpu, 0x1005, 0x800, 0x23, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_sp_zero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x8F0, 0x00);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov a,sp+0xF0\n"
   );

   // assert
   verifyRegisters(cpu, 0x1005, 0x800, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_sp_negative)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x8F0, 0x85);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov a,sp+0xF0\n"
   );

   // assert
   verifyRegisters(cpu, 0x1005, 0x800, 0x85, -1, -1, FLAGS_N);
}

