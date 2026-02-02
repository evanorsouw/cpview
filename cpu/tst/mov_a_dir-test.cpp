

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(mov_tests, mov_a_dir)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x23);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,$1234\n"
   );

   // assert
   EXPECT_EQ(cycles, 4);
   verifyRegisters(cpu, -1, -1, 0x23, -1, -1, FLAGS_NONE);
}

TEST(mov_tests, mov_a_dir_zero)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x00);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,$1234\n"
   );

   // assert
   verifyRegisters(cpu, -1, -1, 0x00, -1, -1, FLAGS_Z);
}

TEST(mov_tests, mov_a_dir_negative)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x9F);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov a,$1234\n"
   );

   // assert
   verifyRegisters(cpu, -1, -1, 0x9F, -1, -1, FLAGS_N);
}

TEST(mov_tests, mov_a_dir_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x1234, 0x12);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$0102\n"
      "mov x,#$0405\n"
      "mov y,#$0607\n"
      "mov a,$1234\n"
   );

   // assert
   verifyRegisters(cpu, 0x100C, 0x0102, -1, 0x0405, 0x0607, FLAGS_NONE);
}
