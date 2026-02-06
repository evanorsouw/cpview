
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(shift_tests, rol_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      rol a
   )");

   // assert
   EXPECT_EQ(cycles, 1);
}

TEST(shift_tests, rol_carry_clear)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0xC2
      clc
      rol a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x84, -1, -1, FLAGS_CN);
}

TEST(shift_tests, rol_carry_set)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x42
      sec
      rol a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x85, -1, -1, FLAGS_N);
}


TEST(shift_tests, rol_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0x80
      clc
      rol a
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1005, -1, 0x00, -1, -1, FLAGS_CZ);
}

