
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(cpy_tests, cpy_dir_indir_regx_cycles)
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
      cpy $2000,[x]
   )");

   // assert
   EXPECT_EQ(cycles, cycles_mov_y + 3 + 10 * 3);
}

TEST(cpy_tests, cpy_dir_indir_regx)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $400
      .byte 0x10,0x11,0x20,0x21,0x22,0x23,0x24,0xFF,0xAA
      .org $1000
      mov sp,#0x800
      mov a,#$FF
      psh a
      mov y,#8
      mov x,#$401
      pop f
      cpy $2000,[x]
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x11);
   EXPECT_EQ(ram.getword(0x2001), 0x20);
   EXPECT_EQ(ram.getword(0x2002), 0x21);
   EXPECT_EQ(ram.getword(0x2003), 0x22);
   EXPECT_EQ(ram.getword(0x2004), 0x23);
   EXPECT_EQ(ram.getword(0x2005), 0x24);
   EXPECT_EQ(ram.getword(0x2006), 0xFF);
   EXPECT_EQ(ram.getword(0x2007), 0xAA);
   EXPECT_EQ(ram.getword(0x2008), 0x00);
   verifyRegisters(cpu, 0x1010, -1, -1, 0x409, 0, FLAGS_EVCNZ);
}

TEST(cpy_tests, cpy_dir_indir_regx_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $400
      .byte 0x10,0x11,0x20,0x21,0x22,0x23,0x24,0xFF,0xAA
      .org $1000
      mov sp,#0x800
      mov a,#$FF
      psh a
      mov y,#8
      mov x,#$401
      pop f
      cpy $2000,[x]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x800, 0xFF, 0x409, 0, FLAGS_EVCNZ);
}
