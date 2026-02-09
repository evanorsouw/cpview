
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(lea_tests, lea_sp_sp_cycles)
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
      lea sp,[sp+0]
   )");

   // assert
   EXPECT_EQ(cycles, 3);
}

TEST(lea_tests, lea_sp_sp_min_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$1234
      lea sp,[sp+0]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, 0x1234, -1, -1, -1, -1);
}

TEST(lea_tests, lea_sp_sp_max_offset)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$0100
      lea sp,[sp+255]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, 0x01FF, -1, -1, -1, -1);
}

TEST(lea_tests, lea_sp_sp_wrap_around)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov sp,#$FF80
      lea sp,[sp+128]
   )");

   // assert
   verifyRegisters(cpu, 0x1005, 0x0000, -1, -1, -1, -1);
}

TEST(lea_tests, lea_sp_sp_no_side_effects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov x,#$0102
      mov y,#$0304
      mov a,#$ff
      mov sp,#$FF80
      psh a
      pop f
      lea sp,[sp+128]
   )");

   // assert
   verifyRegisters(cpu, 0x100F, 0x0000, 0xFF, 0x0102, 0x0304, FLAGS_EVCNZ);
}
