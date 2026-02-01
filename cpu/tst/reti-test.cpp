

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(jmp_tests, reti_cycles)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, FLAGS_NZ);  // F
   ram.setword(0x7FE, 0x04);      // PCL
   ram.setword(0x7FD, 0x10);      // PCH

   const int cycles_mov_sp = 3;

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7FD\n"
      "reti\n"
   );

   // assert
   EXPECT_EQ(cycles, 4 + cycles_mov_sp);
}

TEST(jmp_tests, reti)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, FLAGS_NZ);  // F
   ram.setword(0x7FE, 0x04);      // PCL
   ram.setword(0x7FD, 0x10);      // PCH

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7FD\n"
      "reti\n"
   );

   // assert
   verifyRegisters(cpu, 0x1004, -1, -1, -1, -1, FLAGS_NZ);
}

TEST(jmp_tests, reti_no_sideeffects)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   ram.setword(0x7FF, FLAGS_NZ);  // F
   ram.setword(0x7FE, 0x0E);      // PCL
   ram.setword(0x7FD, 0x10);      // PCH

   // act
   executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "mov sp,#$7FD\n"
      "mov x,#$0102\n"
      "mov y,#$0304\n"
      "mov a,#$ff\n"
      "psh a\n"
      "pop f\n"
      "reti\n"
   );

   // assert
   verifyRegisters(cpu, 0x100E, 0x800, 0xFF, 0x0102, 0x0304, FLAGS_NZ);
}
