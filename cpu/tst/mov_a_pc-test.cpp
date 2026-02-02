


#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_pc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,pc+23\n"
   );

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(mov_tests, mov_a_pc)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // PC after fetching instruction and operand is 0x1002, so pc+0x20 = 0x1014
   ram.setword(0x1002+0x20, 0x23);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,pc+0x20\n"
   );

   // assert
   verifyRegisters(cpu, 0x1002, -1, 0x23, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_pc_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1002+0x7F, 0x00);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,pc+0x7F\n"
   );

   // assert
   verifyRegisters(cpu, 0x1002, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_pc_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1002-0x80, 0x85);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,pc-0x80\n"
   );

   // assert
   verifyRegisters(cpu, 0x1002, -1, 0x85, -1, -1, FLAGS_N);
}

