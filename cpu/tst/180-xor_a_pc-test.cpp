
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(xor_tests, xor_a_pc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      xor a,[pc+0x20]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(xor_tests, xor_a_pc)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // mov a at 0x1000 (2 bytes), xor a,[pc+0x20] at 0x1002 (2 bytes)
   // PC after offset read = 0x1004, effective address = 0x1004 + 0x20 = 0x1024
   ram.setword(0x1024, 0b00001111);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b00111111
      xor a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0b00110000, -1, -1, FLAGS_NONE);
}

TEST(xor_tests, xor_a_pc_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1024, 0b01010101);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b01010101
      xor a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(xor_tests, xor_a_pc_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1024, 0b01110000);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,#0b11000000
      xor a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0b10110000, -1, -1, FLAGS_N);
}

TEST(xor_tests, xor_a_pc_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // preamble ends at 0x100D, xor a,[pc+0x20] at 0x100D (2 bytes)
   // PC after offset read = 0x100F, effective address = 0x100F + 0x20 = 0x102F
   ram.setword(0x102F, 0xFF);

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
      xor a,[pc+0x20]
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0102, 0x00, 0x0405, 0x0607, FLAGS_EVCZ);
}
