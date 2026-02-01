

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(pop_tests, pop_all_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, 0x06);  // A
   ram.setword(0x7FE, 0x05);  // XH
   ram.setword(0x7FD, 0x04);  // XL
   ram.setword(0x7FC, 0x03);  // YH
   ram.setword(0x7FB, 0x02);  // YL
   ram.setword(0x7FA, FLAGS_NZ);  // F
   ram.setword(0x7F9, 0x10);  // PCH
   ram.setword(0x7F8, 0x04);  // PCL

   const int cycles_mov_sp = 3;

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7F8\n"
      "pop all\n"
   );

   // assert
   EXPECT_EQ(cycles, 9 + cycles_mov_sp);
}

TEST(pop_tests, pop_all)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, 0x06);  // A
   ram.setword(0x7FE, 0x05);  // XH
   ram.setword(0x7FD, 0x04);  // XL
   ram.setword(0x7FC, 0x03);  // YH
   ram.setword(0x7FB, 0x02);  // YL
   ram.setword(0x7FA, FLAGS_NZ);  // F
   ram.setword(0x7F9, 0x10);  // PCH
   ram.setword(0x7F8, 0x04);  // PCL

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7F8\n"
      "pop all\n"
   );

   // assert
   verifyRegisters(cpu, 0x1004, 0x800, 0x06, 0x0504, 0x0302, FLAGS_NZ);
}
