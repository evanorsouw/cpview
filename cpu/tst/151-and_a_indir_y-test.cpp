
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(and_tests, and_a_indir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      and a,[$1234+y]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(and_tests, and_a_indir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#0b00111111
      and a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, -1, 0b00010101, -1, 0x0010, FLAGS_NONE);
}

TEST(and_tests, and_a_indir_y_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#0b10101010
      and a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, -1, 0x00, -1, 0x0010, FLAGS_Z);
}

TEST(and_tests, and_a_indir_y_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0b11110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#$FF
      and a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, -1, 0xF0, -1, 0x0010, FLAGS_N);
}

TEST(and_tests, and_a_indir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1607, 0x20);
   ram.setword(0x1608, 0x00);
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
      and a,[$1000+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0x0F, 0x0405, 0x0607, FLAGS_EVC);
}
