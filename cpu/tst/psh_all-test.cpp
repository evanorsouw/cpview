

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(psh_tests, psh_all_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "psh all\n"
   );

   // assert
   EXPECT_EQ(cycles, 9);
}

TEST(psh_tests, psh_all)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov x,#0x0405\n"
      "mov y,#0x0607\n"
      "mov a,#$FF\n"
      "psh a\n"
      "pop f\n"
      "psh all\n"
   );

   // assert
   EXPECT_EQ(ram.getword(0x7FF), 0xFF);	 // A
   EXPECT_EQ(ram.getword(0x7FE), 0x04);  // XH
   EXPECT_EQ(ram.getword(0x7FD), 0x05);  // XL
   EXPECT_EQ(ram.getword(0x7FC), 0x06);  // YH
   EXPECT_EQ(ram.getword(0x7FB), 0x07);  // YL
   EXPECT_EQ(ram.getword(0x7FA), 0x2F);  // flags
   EXPECT_EQ(ram.getword(0x7F9), 0x10);  // PCH
   EXPECT_EQ(ram.getword(0x7F8), 0x0E);  // PCL
}

TEST(psh_tests, psh_all_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$800\n"
      "mov x,#0x0405\n"
      "mov y,#0x0607\n"
      "mov a,#$FF\n"
      "psh a\n"
      "pop f\n"
      "psh all\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, 0x07F8, 0xFF, 0x0405, 0x0607, FLAGS_EVCNZ);
}


