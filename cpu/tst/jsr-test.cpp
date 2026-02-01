

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jsr_tests, jsr_direct)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int cycle_mov_sp_and_nop = 4;

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word start\n"
      ".org $0FFA\n"
      "start: mov sp,#$800\n"
      "jsr sub\n"
      "sub: nop\n"
   );

   // assert
   EXPECT_EQ(cycles, 5 + cycle_mov_sp_and_nop);
   verifyRegisters(cpu, 0x1001, 0x7FE, -1, -1, -1, -1);
   EXPECT_EQ(ram.getword(0x7FF), 0x00);   // PCL
   EXPECT_EQ(ram.getword(0x7FE), 0x10);   // PCH
}

TEST(jsr_tests, jsr_direct_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word start\n"
      ".org $1000\n"
      "start: mov sp,#$0102\n"
      "mov x,#$0304\n"
      "mov y,#$0506\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "jsr sub\n"
      "sub: nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x1011, 0x0100, 0xFF, 0x0304, 0x0506, FLAGS_EVCNZ);
}
