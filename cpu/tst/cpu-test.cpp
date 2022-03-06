
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "digitalsim.h"
#include "cpu_test.h"

using namespace cpview;

TEST(cpu_tests, reset)
{
    // arrange
    auto cpu = createCPU();
    auto sys = cpu.getsystem();
    auto clk = cpu.clk();

    // act/assert
    verifyRegisters("reset0", cpu, -1, -1, -1, -1, -1, -1);
    sys.stepRisingEdges(clk, 1);
    verifyRegisters("reset1", cpu, -1, -1, -1, -1, -1, -1);
    sys.stepRisingEdges(clk, 1);
    verifyRegisters("reset2", cpu, -1, -1, -1, -1, -1, -1);
    sys.stepRisingEdges(clk, 1);
    verifyRegisters("reset3", cpu, -1, -1, 0x00, 0x00, 0x00, 0x00);
    sys.stepRisingEdges(clk, 1);
    verifyRegisters("reset4", cpu, 0x0000, -1, 0x00, 0x00, 0x00, 0x00);
    sys.stepRisingEdges(clk, 1);
    verifyRegisters("reset5", cpu, 0x0000, 0xFFFF, 0x00, 0x00, 0x00, 0x00);
    ASSERT_EQ(cpu.instructionstart(), true);
    ASSERT_EQ(cpu.cycles().getvalue(), RESET_CYCLES);
}

