
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_sp_a_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov [sp+0],a
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(mov_tests, mov_sp_a)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$42
      mov [sp+5],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x0805), 0x42);
   verifyRegisters(cpu, 0x1007, 0x0800, 0x42, -1, -1, -1);
}

TEST(mov_tests, mov_sp_a_zero_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$23
      mov [sp+0],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x0800), 0x23);
   verifyRegisters(cpu, 0x1007, 0x0800, 0x23, -1, -1, -1);
}

TEST(mov_tests, mov_sp_a_max_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0800
      mov a,#$9F
      mov [sp+255],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x08FF), 0x9F);
   verifyRegisters(cpu, 0x1007, 0x0800, 0x9F, -1, -1, -1);
}

TEST(mov_tests, mov_sp_a_no_sideeffects)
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
      mov [sp+10],a
   )");

   // assert
   EXPECT_EQ(ram.getword(0x010C), 0xFF);
   verifyRegisters(cpu, 0x100F, 0x0102, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}
