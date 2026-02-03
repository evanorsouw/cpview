

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_indir_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[$1234]
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(mov_tests, mov_a_indir)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234 points to $2000, value at $2000 is 0x23
   ram.setword(0x1234, 0x20);  // high byte of pointer
   ram.setword(0x1235, 0x00);  // low byte of pointer
   ram.setword(0x2000, 0x23);  // actual value

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, -1, -1, 0x23, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_indir_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234 points to $2000, value at $2000 is 0x00
   ram.setword(0x1234, 0x20);  // high byte of pointer
   ram.setword(0x1235, 0x00);  // low byte of pointer
   ram.setword(0x2000, 0x00);  // actual value

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, -1, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_indir_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234 points to $2000, value at $2000 is 0x9F
   ram.setword(0x1234, 0x20);  // high byte of pointer
   ram.setword(0x1235, 0x00);  // low byte of pointer
   ram.setword(0x2000, 0x9F);  // actual value

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, -1, -1, 0x9F, -1, -1, FLAGS_N);
}

TEST(mov_tests, mov_a_indir_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234 points to $2000
   ram.setword(0x1234, 0x20);  // high byte of pointer
   ram.setword(0x1235, 0x00);  // low byte of pointer
   ram.setword(0x2000, 0x12);  // actual value

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a, #$ff
      psh a
      pop f
      mov a,[$1234]
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, -1, 0x0405, 0x0607, FLAGS_EVC);
}
