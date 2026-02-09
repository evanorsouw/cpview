
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(set_tests, set_dir_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int cycles_mov_y = 3;

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#10
      set $2000,a
   )");

   // assert
   EXPECT_EQ(cycles, cycles_mov_y + 3 + 10 * 2);
}

TEST(set_tests, set_dir)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#0x800
      mov a,#$00
      psh a
      mov y,#8
      mov a,#$5A
      mov x,#$1234      ; not used 
      pop f
      set $2000,a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x5A);
   EXPECT_EQ(ram.getword(0x2001), 0x5A);
   EXPECT_EQ(ram.getword(0x2002), 0x5A);
   EXPECT_EQ(ram.getword(0x2003), 0x5A);
   EXPECT_EQ(ram.getword(0x2004), 0x5A);
   EXPECT_EQ(ram.getword(0x2005), 0x5A);
   EXPECT_EQ(ram.getword(0x2006), 0x5A);
   EXPECT_EQ(ram.getword(0x2007), 0x5A);
   EXPECT_EQ(ram.getword(0x2008), 0x00);
   verifyRegisters(cpu, 0x1012, 0x800, 0x5A, 0x1234, 0, FLAGS_Z);
}
