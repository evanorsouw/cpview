
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(and_tests, and_a_sp_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      and a,[sp+4]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(and_tests, and_a_sp)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#0b00111111
      and a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, 0x0800, 0b00010101, -1, -1, FLAGS_NONE);
}

TEST(and_tests, and_a_sp_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#0b10101010
      and a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, 0x0800, 0x00, -1, -1, FLAGS_Z);
}

TEST(and_tests, and_a_sp_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0b11110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$FF
      and a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, 0x0800, 0xF0, -1, -1, FLAGS_N);
}

TEST(and_tests, and_a_sp_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0106, 0x0F);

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
      and a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x0F, 0x0405, 0x0607, FLAGS_EVC);
}
