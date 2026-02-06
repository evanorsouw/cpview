
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(sbc_tests, sbc_a_indir_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      sbc a,[$1234+x]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(sbc_tests, sbc_a_indir_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$0010
      mov a,#$05
      sec
      sbc a,[$1234+x]
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 0x02, 0x0010, -1, FLAGS_C);
}

TEST(sbc_tests, sbc_a_indir_x_with_borrow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0x03);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$0010
      mov a,#$05
      clc
      sbc a,[$1234+x]
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 0x01, 0x0010, -1, FLAGS_C);
}

TEST(sbc_tests, sbc_a_indir_x_borrow_out)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0x02);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$0010
      mov a,#$01
      sec
      sbc a,[$1234+x]
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 0xFF, 0x0010, -1, FLAGS_N);
}

TEST(sbc_tests, sbc_a_indir_x_overflow)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 100);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$0010
      mov a,#-100
      sec
      sbc a,[$1234+x]
   )");

   // assert
   verifyRegisters(cpu, 0x1009, -1, 56, 0x0010, -1, FLAGS_VC);
}

TEST(sbc_tests, sbc_a_indir_x_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1405, 0x20);
   ram.setword(0x1406, 0x00);
   ram.setword(0x2000, 0x01);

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
      sbc a,[$1000+x]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFE, 0x0405, 0x0607, FLAGS_ECN);
}
