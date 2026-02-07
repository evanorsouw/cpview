
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(cmp_tests, cmp_a_sp_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      cmp a,[sp+4]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(cmp_tests, cmp_a_sp)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$05
      sec
      cmp a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, 0x0800, 0x05, -1, -1, FLAGS_C);
}

TEST(cmp_tests, cmp_a_sp_with_borrow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$05
      clc
      cmp a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, 0x0800, 0x05, -1, -1, FLAGS_C);
}

TEST(cmp_tests, cmp_a_sp_borrow_out)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0x02);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$01
      sec
      cmp a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, 0x0800, 0x01, -1, -1, FLAGS_N);
}

TEST(cmp_tests, cmp_a_sp_overflow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 100);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#-100
      sec
      cmp a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, 0x0800, 156, -1, -1, FLAGS_VC);
}

TEST(cmp_tests, cmp_a_sp_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0106, 0x01);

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
      cmp a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_ECN);
}
