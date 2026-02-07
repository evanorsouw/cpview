
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(cmp_tests, cmp_a_yinc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      cmp a,[y+]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(cmp_tests, cmp_a_yinc)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#$05
      sec
      cmp a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 0x05, -1, 0x2001, FLAGS_C);
}

TEST(cmp_tests, cmp_a_yinc_with_borrow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#$05
      clc
      cmp a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 0x05, -1, 0x2001, FLAGS_C);
}

TEST(cmp_tests, cmp_a_yinc_borrow_out)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 0x02);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#$01
      sec
      cmp a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 0x01, -1, 0x2001, FLAGS_N);
}

TEST(cmp_tests, cmp_a_yinc_overflow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x2000, 100);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$2000
      mov a,#-100
      sec
      cmp a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, 156, -1, 0x2001, FLAGS_VC);
}

TEST(cmp_tests, cmp_a_yinc_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0607, 0x01);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a,#$ff
      psh a
      pop f
      cmp a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x100E, 0x0102, 0xFF, 0x0405, 0x0608, FLAGS_ECN);
}
