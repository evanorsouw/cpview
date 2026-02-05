
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(xor_tests, xor_a_indir_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      xor a,[$1234]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(xor_tests, xor_a_indir)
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
      mov a,#0b00111111
      xor a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0b00110000, -1, -1, FLAGS_NONE);
}

TEST(xor_tests, xor_a_indir_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b01010101
      xor a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(xor_tests, xor_a_indir_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0b01110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b11000000
      xor a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0b10110000, -1, -1, FLAGS_N);
}

TEST(xor_tests, xor_a_indir_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x20);
   ram.setword(0x1235, 0x00);
   ram.setword(0x2000, 0xFF);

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
      xor a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0x00, 0x0405, 0x0607, FLAGS_EVCZ);
}
