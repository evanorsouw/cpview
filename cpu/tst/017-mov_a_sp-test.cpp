
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_sp_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[sp+23]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(mov_tests, mov_a_sp)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x8F0, 0x23);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov a,[sp+0xF0]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, 0x800, 0x23, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_sp_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x8F0, 0x00);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov a,[sp+0xF0]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, 0x800, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_sp_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x8F0, 0x85);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$800
      mov a,[sp+0xF0]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, 0x800, 0x85, -1, -1, FLAGS_N);
}

