
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_indir_x_a_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [$1234+x],a
   )");

   // assert
   EXPECT_EQ(cycles, 6);
}

TEST(mov_tests, mov_indir_x_a)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234+2=$1236 points to $2000
   ram.setword(0x1236, 0x20);  // high byte of pointer
   ram.setword(0x1237, 0x00);  // low byte of pointer

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#2
      mov a,#$42
      mov [$1234+x],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0x42);
   verifyRegisters(cpu, 0x1008, -1, 0x42, 0x0002, -1, -1);
}

TEST(mov_tests, mov_indir_x_a_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // pointer at $1234+$0405=$1639 points to $2000
   ram.setword(0x1639, 0x20);  // high byte of pointer
   ram.setword(0x163A, 0x00);  // low byte of pointer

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
      mov [$1234+x],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x2000), 0xFF);
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}
