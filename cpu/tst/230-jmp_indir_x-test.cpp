
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jmp_tests, jmp_indir_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x10);
   ram.setword(0x2001, 0x03);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      jmp [$2000+X]
   )");

   // assert
   EXPECT_EQ(cycles, 5);
}

TEST(jmp_tests, jmp_indir_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x10);
   ram.setword(0x2001, 0x05);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $302
      .word $1300
      .org $1000
      mov x,#0x0102
      jmp [$0200+X]
      mov a,#1
      .org $1300
   )");

   // assert
   verifyRegisters(cpu, 0x1300, -1, 0, 0x0102, -1, -1);
}

TEST(jmp_tests, jmp_indir_x_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x10);
   ram.setword(0x2001, 0x12);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $605
      .word $1300
      .org $1000
      mov sp,#$0102
      mov a,#$ff
      psh a
      mov a,#$03
      mov x,#$0405
      mov y,#$0607
      pop f
      jmp [$0200+X]
      mov a,#1
      .org $1300
   )");

   // assert
   verifyRegisters(cpu, 0x1300, 0x0102, 0x03, 0x0405, 0x0607, FLAGS_EVCNZ);
}

