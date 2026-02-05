
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(xor_tests, xor_a_sp_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      xor a,[sp+4]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(xor_tests, xor_a_sp)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#0b00111111
      xor a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, 0x0800, 0b00110000, -1, -1, FLAGS_NONE);
}

TEST(xor_tests, xor_a_sp_zero)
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
      mov a,#0b01010101
      xor a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, 0x0800, 0x00, -1, -1, FLAGS_Z);
}

TEST(xor_tests, xor_a_sp_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0804, 0b01110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#0b11000000
      xor a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x1007, 0x0800, 0b10110000, -1, -1, FLAGS_N);
}

TEST(xor_tests, xor_a_sp_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x0106, 0xFF);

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
      xor a,[sp+4]
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x00, 0x0405, 0x0607, FLAGS_EVCZ);
}
