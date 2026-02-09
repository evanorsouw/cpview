
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(cpy_tests, cpy_indir_regx_dir_cycles)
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
      cpy [x],$2000
   )");

   // assert
   EXPECT_EQ(cycles, cycles_mov_y + 3 + 10 * 3);
}

TEST(cpy_tests, cpy_indir_regx_dir)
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
      mov x,#$600
      pop f
      cpy [x],$401
   )");
   
   // assert
   EXPECT_EQ(ram.getword(0x0600), 0x11);
   EXPECT_EQ(ram.getword(0x0601), 0x20);
   EXPECT_EQ(ram.getword(0x0602), 0x21);
   EXPECT_EQ(ram.getword(0x0603), 0x22);
   EXPECT_EQ(ram.getword(0x0604), 0x23);
   EXPECT_EQ(ram.getword(0x0605), 0x24);
   EXPECT_EQ(ram.getword(0x0606), 0xFF);
   EXPECT_EQ(ram.getword(0x0607), 0xAA);
   EXPECT_EQ(ram.getword(0x0608), 0x00);
   verifyRegisters(cpu, 0x1010, -1, -1, 0x608, 0, FLAGS_EVCNZ);
}

TEST(cpy_tests, cpy_indir_regx_dir_no_sideeffects)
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
      cpy [x],$2000
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x800, 0xFF, 0x409, 0, FLAGS_EVCNZ);
}
