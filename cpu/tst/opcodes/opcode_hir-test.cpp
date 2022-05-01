
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

TEST(cpu_tests, opcode_hir)
{
    // arrange
    sim::system sys;
    sim::input irq(sys, sim::wirestate::high());
    auto cpu = createCPU(irq);
    sim::memory ram(cpu.getsystem(), 16, 8);
    assemble(cpu, ram, 0,
        ".byte 1\n"
        ".byte 0\n"
        ".byte 0\n"
        ".byte 4\n"
        "mov a,#201\n"
        "mov x,#202\n"
        "mov y,#203\n"
        "sec\n"
        "nop\n"
        "nop\n"
        "nop\n");
    assemble(cpu, ram, 0x100,
        "psh flags\n"
        "pop x\n"
        "rti\n");
    executeTill(cpu, ram, 11);

    // act
    irq = sim::wirestate::low();
    auto cycles1 = executeTill(cpu, ram, 13);
    irq = sim::wirestate::high();
    auto cycles2 = executeTill(cpu, ram, 14);

    // assert
    EXPECT_EQ(cycles1, 2);
    EXPECT_EQ(cycles2,
        7 +
        cpu.getInstruction("psh flags").cycles() +
        cpu.getInstruction("pop x").cycles() +
        cpu.getInstruction("rti").cycles() +
        cpu.getInstruction("nop").cycles());
    verifyRegisters(cpu, 14, 0xFFFF, 201, FLAGS_ICN, 203, FLAGS_CN);
}

