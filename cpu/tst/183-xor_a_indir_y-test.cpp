
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(xor_tests, xor_a_indir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      xor a,[$1234+y]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(xor_tests, xor_a_indir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#0b00111111
      xor a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, -1, 0b00110000, -1, 0x0010, FLAGS_NONE);
}

TEST(xor_tests, xor_a_indir_y_zero)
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
      mov a,#0b01010101
      xor a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, -1, 0x00, -1, 0x0010, FLAGS_Z);
}

TEST(xor_tests, xor_a_indir_y_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1244, 0x20);
   ram.setword(0x1245, 0x00);
   ram.setword(0x2000, 0b01110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0010
      mov a,#0b11000000
      xor a,[$1234+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1008, -1, 0b10110000, -1, 0x0010, FLAGS_N);
}

TEST(xor_tests, xor_a_indir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1607, 0x20);
   ram.setword(0x1608, 0x00);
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
      xor a,[$1000+y]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0x00, 0x0405, 0x0607, FLAGS_EVCZ);
}
