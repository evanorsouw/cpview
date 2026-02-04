
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_y_pc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,[pc+0]
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_y_pc_min_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word start
      .org start-128+2
      .word $1234
      .org $1000
start: mov y,[pc-128]
       nop
   )");

   // assert
   verifyRegisters(cpu, 0x1003, -1, -1, -1, 0x1234, FLAGS_NONE);
}

TEST(mov_tests, mov_y_pc_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word start
      .org start-6+2
      .word 0x0000
      .org $1000
start: mov y,[pc-6]
       nop
   )");

   // assert
   verifyRegisters(cpu, 0x1003, -1, -1, -1, 0x0000, FLAGS_Z);
}

TEST(mov_tests, mov_y_pc_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word start
      .org $1000
start: mov sp,#$0102
       mov x,#$0405
       mov y,#$0607
       mov a,#$ff
       psh a
       pop f
       mov y,[pc-14]
       nop
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0102, FLAGS_EVCN);
}

