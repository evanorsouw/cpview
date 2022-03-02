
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
    sys.stepRisingEdges(clk, 5);

    return cpu;
}

void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int flags)
{
    EXPECT_EQ(cpu.pc().getvalue(), pc) << tst;
    EXPECT_EQ(cpu.sp().getvalue(), sp) << tst;
    EXPECT_EQ(cpu.a().getvalue(), a) << tst;
    EXPECT_EQ(cpu.x().getvalue(), x) << tst;
    EXPECT_EQ(cpu.flags().getvalue(), flags) << tst;
}

int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string initcode, std::string code)
{
    auto sys = cpu.getsystem();

    ram.setaddress(cpu.address());
    ram.setdata(cpu.databus());
    cpu.databus().connect(ram.q());
    ram.setcs(sys.low());
    ram.setoe(!cpu.rd());
    ram.setwe(!cpu.wr());

    auto bytes = cpu.assemble(0, initcode);
    for (auto i = 0u; i < bytes.size(); ++i)
    {
        ram.setword(i, bytes[i]);
    }
    auto address = bytes.size();
    sys.stepTillClockedCondition(cpu.clk(), [&] { return cpu.pc().getvalue() == address; });
    auto cycles = cpu.cycles().getvalue();

    bytes = cpu.assemble(address, code);
    for (auto i = 0u; i < bytes.size(); ++i)
    {
        ram.setword(bytes.size() + i, bytes[i]);
    }
    address += bytes.size();
    sys.stepTillClockedCondition(cpu.clk(), [&] { return cpu.pc().getvalue() == address; });
    cycles = cpu.cycles().getvalue() - cycles;
    return cycles;
}

