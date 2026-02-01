
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "testhelpers.h"

using namespace cpview;

TEST(cpu_tests, reset_vector)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   const int expected_reset_clocks = 4;

   // act
   auto cycles = executeTillEnd(cpu, ram,
      ".org $FFFE\n"
      ".word 0x1000\n"
      ".org $1000\n"
      "nop\n"
   );

   // assert
   verifyRegisters(cpu, 0x1001, -1, 0, 0, 0, FLAGS_Z);
   EXPECT_EQ(cpu.cycles().getvalue().value(), expected_reset_clocks);
}

TEST(cpu_tests, irq_vector)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   sim::input irq(cpu.system());
   cpu.setirq(irq);

   irq = 0;   // raise IRQ (active low)

   const int expected_clocks =
      3 +      // reset
      3 + 1 +  // mov + sei
      6;       // vector handler

   // act
   auto cycles = executeTillEnd(cpu, ram,
      R"(
       .org $FFFE
       .word 0x1000
       .org $FFFC
       .word 0x1200
       .org $1000
       sei              ; enable interrupts
       mov sp, #$800    ; this instruction will still be executed
       ; at this point (PC=0x1005 the IRQ is triggered)
       .org $1200
    )");

   // assert
   EXPECT_EQ(ram.getword(0x7FF), 0x31);  // EI...Z
   EXPECT_EQ(ram.getword(0x7FE), 0x04);  // PCL
   EXPECT_EQ(ram.getword(0x7FD), 0x10);  // PCH
   verifyRegisters(cpu, 0x1200, 0x7FD, 0, 0, 0, FLAGS_IZ);
   EXPECT_EQ(cpu.cycles().getvalue().value(), expected_clocks);
}

TEST(cpu_tests, continue_after_irq)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   sim::reset irq(cpu.clk(), 10);
   cpu.setirq(irq);

   // act
   executeTillEnd(cpu, ram,
      R"(
       .org $FFFE
       .word 0x1200
       .org $FFFC
       .word 0x1000
       .org $1000
       mov A, #$98
       reti
       .org $1200
       sei              ; enable interrupts
       mov sp, #$800    ; next instruction after sei is still executed
       mov x, #1
       nop
    )");

   // assert
   verifyRegisters(cpu, 0x1208, 0x800, 0x98, 1, 0, FLAGS_E);
}

TEST(cpu_tests, illegal_instruction_vector)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);
   sim::input irq(cpu.system());

   const int expected_clocks =
      3 +      // reset
      3 +      // mov sp
      6;       // illegal vector handler
        
   // act
   executeTillEnd(cpu, ram,
      R"(
       .org $FFFE
       .word 0x1000
       .org $FFFA
       .word 0x1200
       .org $1000
       mov sp, #$800
       .byte 0xFE     ; illegal instruction
       .org $1200
    )");

   // assert
   EXPECT_EQ(ram.getword(0x7FF), 0x01);  // .....Z
   EXPECT_EQ(ram.getword(0x7FE), 0x04);  // PCL
   EXPECT_EQ(ram.getword(0x7FD), 0x10);  // PCH
   verifyRegisters(cpu, 0x1200, 0x7FD, 0, 0, 0, FLAGS_Z);
   EXPECT_EQ(cpu.cycles().getvalue().value(), expected_clocks);
}
TEST(cpu_tests, continue_after_illegal_instruction)
{
   // arrange  
   auto cpu = createCPU();
   sim::memory ram(cpu.system(), 16, 8);

   // act
   executeTillEnd(cpu, ram,
      R"(
       .org $FFFE
       .word 0x1200
       .org $FFFA
       .word 0x1000
       .org $1000
       mov A, #$98
       reti
       .org $1200
       mov sp, #$800
       .byte 0xfe    ; illegal instruction
       mov x, #1
       nop
    )");

   // assert
   verifyRegisters(cpu, 0x1208, 0x800, 0x98, 1, 0, FLAGS_NONE);
}
