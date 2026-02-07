
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jmp_tests, jmp_dir_x_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      jmp $1005+X
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(jmp_tests, jmp_dir_x)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#0x0102
      jmp $1005+X
      mov a,#1
      .org $1107
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1108, -1, 0, -1, -1, -1);
}

TEST(jmp_tests, jmp_dir_x_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov a,#$ff
      psh a
      mov a,#$03
      mov x,#$0405
      mov y,#$0607
      pop f
      jmp $1012+X
      mov A, 0x01
      .org $1417
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1418, -1, 0x03, 0x0405, 0x0607, FLAGS_EVCNZ);
}

