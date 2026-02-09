
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(lea_tests, lea_y_sp_cycles)
{
   // arrange
   auto cpu = createCPU();
   cpu.system().whenundefined(sim::undefinedbehavior::low);
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      lea y,[sp+0]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(lea_tests, lea_y_sp)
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
      lea y,[sp+4]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1006, 0x0800, -1, -1, 0x0804, FLAGS_NONE);
}

TEST(lea_tests, lea_y_sp_zero_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0000
      lea y,[sp+0]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1006, 0x0000, -1, -1, 0x0000, FLAGS_Z);
}

TEST(lea_tests, lea_y_sp_no_sideeffects)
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
      lea y,[sp+4]
      nop
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, 0xFF, 0x0405, 0x0106, FLAGS_EVCN);
}

