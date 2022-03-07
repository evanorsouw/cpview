
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "cpu.h"
#include "cpu_test.h"
#include "digitalsim.h"

cpview::cpu createCPU()
{
    sim::system sys;
    sim::clock clk(sys, 100);
    sim::input reset(sys, "reset", sim::wirestate::low());
    cpview::cpu cpu(clk, reset);
    sys.stepRisingEdges(clk, 1);
    reset = sim::wirestate::high();

    return cpu;
}

void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags)
{
    if (pc != -1) EXPECT_EQ(cpu.pc().getvalue(), pc) << tst;
    if (sp != -1) EXPECT_EQ(cpu.sp().getvalue(), sp) << tst;
    if (a != -1) EXPECT_EQ(cpu.a().getvalue(), a) << tst;
    if (x != -1) EXPECT_EQ(cpu.x().getvalue(), x) << tst;
    if (y != -1) EXPECT_EQ(cpu.y().getvalue(), y) << tst;
    if (y != -1) EXPECT_EQ(cpu.flags().getvalue(), flags) << tst;
}

void verifyRegisters(cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags)
{
    verifyRegisters("", cpu, pc, sp, a, x, y, flags);
}

int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string code, int maxCycles)
{
    auto sys = cpu.getsystem();

    std::string initcode;
    auto idx = code.find("\n-\n");
    if (idx != -1)
    {
        initcode = code.substr(0, idx);
        code = code.substr(idx + 3);
    }

    ram.setaddress(cpu.address());
    ram.setdata(cpu.databus());
    cpu.databus().connect(ram.q());
    ram.setcs(sys.low());
    ram.setoe(!cpu.rd());
    ram.setwe(!cpu.wr());

    auto initbytes = cpu.assemble(0, initcode);
    for (auto i = 0u; i < initbytes.size(); ++i)
    {
        ram.setword(i, initbytes[i]);
    }
    auto initAddress = initbytes.size();
    auto bytes = cpu.assemble(initAddress, code);
    for (auto i = 0u; i < bytes.size(); ++i)
    {
        ram.setword(initAddress + i, bytes[i]);
    }
    auto address = initAddress + bytes.size();

	auto cycles = 0;
    if (initAddress > 0)
    {
        sys.stepTillClockedCondition(cpu.clk(), [&]
        {
            auto cycles = cpu.cycles().getvalue();
            auto pc = cpu.pc().getvalue();
            return (pc == initAddress && cpu.instructionstart()) || (cycles > maxCycles);
        });
        cycles = cpu.cycles().getvalue();
    }
    else
    {
        cycles = RESET_CYCLES;
    }

    sys.stepTillClockedCondition(cpu.clk(), [&]
    {
        auto cycles = cpu.cycles().getvalue();
        auto pc = cpu.pc().getvalue();
        return (pc == address && cpu.instructionstart()) || (cycles > maxCycles);
    });
    cycles = cpu.cycles().getvalue() - cycles;
    return cycles;
}

