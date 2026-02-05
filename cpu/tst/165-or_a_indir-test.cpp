
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(or_tests, or_a_indir_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      or a,[$1234]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(or_tests, or_a_indir)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b00110000
      or a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0b00111111, -1, -1, FLAGS_NONE);
}

TEST(or_tests, or_a_indir_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x00
      or a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(or_tests, or_a_indir_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b10000000
      or a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0b10001111, -1, -1, FLAGS_N);
}

TEST(or_tests, or_a_indir_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0x0F);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a,#0xFF
      psh a
      pop f
      or a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVCN);
}
