


#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_dir_y_cycles)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,$1234+y\n"
   );

   // assert
   EXPECT_EQ(cycles, 4);
}

TEST(mov_tests, mov_a_dir_y)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x123, 0x23);

   // act
   auto cycles = executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#$123
      mov a,$1234+y
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x23, -1, 0x123, FLAGS_NONE);
}

TEST(mov_tests, mov_a_dir_y_zero)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword((0x1234+0xF000) & 0xFFFF, 0x00);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov y,#0xF000
      mov a,$1234+y
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x00, -1, 0xF000, FLAGS_Z);
}

TEST(mov_tests, mov_a_dir_y_negative)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234+0x89AB, 0x9F);

   // act
   executeTillEnd(cpu, ram, R"(
      .org $FFFE
      .word 0x1000
      .org $1000
      mov Y,#$89AB
      mov a,$1234+y
   )");

   // assert
   verifyRegisters(cpu, 0x1006, -1, 0x9F, -1, 0x89AB, FLAGS_N);
}

TEST(mov_tests, mov_a_dir_y_no_sideeffects)
{
   // arrange
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234 + 0x607, 0x23);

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
      mov a,$1234+y
   )");

   // assert
   verifyRegisters(cpu, 0x1010, 0x0102, -1, 0x0405, 0x0607, FLAGS_EVC);
}
