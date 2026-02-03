
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_yinc_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov a,[y+]
   )");

   // assert
   EXPECT_EQ(cycles, 2);
}

TEST(mov_tests, mov_a_yinc)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x12);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$1234
      mov a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x12, -1, 0x1235, FLAGS_NONE);
}

TEST(mov_tests, mov_a_yinc_zero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword((0xF000) & 0xFFFF, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#0xF000
      mov a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x00, -1, 0xF001, FLAGS_Z);
}

TEST(mov_tests, mov_a_yinc_negative)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x89AB, 0x9F);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$89AB
      mov a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x1004, -1, 0x9F,-1,  0x89AC, FLAGS_N);
}

TEST(mov_tests, mov_a_yinc_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x607, 0x23);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0102
      mov x,#$0405
      mov y,#$0607
      mov a, #$ff
      psh a
      pop f
      mov a,[y+]
   )");

   // assert
   verifyRegisters(cpu, 0x100e, 0x0102, -1, 0x0405, 0x0608, FLAGS_EVC);
}
