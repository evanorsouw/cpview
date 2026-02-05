
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(lea_tests, lea_x_dir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      lea x,$1234+y
   )");

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(lea_tests, lea_x_dir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$0100
      lea x,$1234+y
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x1334, 0x0100, FLAGS_NONE);
}

TEST(lea_tests, lea_x_dir_y_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$EDCC
      lea x,$1234+y
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1007, -1, -1, 0x0000, 0xEDCC, FLAGS_Z);
}

TEST(lea_tests, lea_x_dir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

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
      lea x,$1000+y
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1011, 0x0102, 0xFF, 0x1607, 0x0607, FLAGS_EVCN);
}

