//
//#include <algorithm>
//
//#include "gtest/gtest.h"
//#include "gmock/gmock.h"
//
//#include "cpu.h"
//#include "cpu_test.h"
//#include "digitalsim.h"
//
//cpview::cpu createCPU(const sim::input &irq)
//{
//    sim::system sys = irq.getsystem();
//    sim::clock clk(sys, 100);
//    sim::input reset(sys, "reset", sim::wirestate::low());
//    cpview::cpu cpu(clk, reset, irq);
//    sys.stepRisingEdges(clk, 1);
//    reset = sim::wirestate::high();
//
//    return cpu;
//}
//
//cpview::cpu createCPU()
//{
//    sim::system sys;
//    sim::clock clk(sys, 100);
//    sim::input reset(sys, "reset", sim::wirestate::low());
//    sim::input irq(sys, "irq", sim::wirestate::high());
//    cpview::cpu cpu(clk, reset, irq);
//    sys.stepRisingEdges(clk, 1);
//    reset = sim::wirestate::high();
//
//    return cpu;
//}
//
//uint32_t assemble(cpview::cpu& cpu, sim::memory& ram, uint32_t address, std::string code)
//{
//    auto sys = cpu.getsystem();
//    ram.setaddress(cpu.address());
//    ram.setdata(cpu.databus());
//    cpu.databus().connect(ram.q());
//    ram.setcs(sys.low());
//    ram.setoe(!cpu.rd());
//    ram.setwe(!cpu.wr());
//
//    auto bytes = cpu.assemble(address, code);
//    for (auto i = 0u; i < bytes.size(); ++i)
//    {
//        ram.setword(address + i, bytes[i]);
//    }
//    return address + bytes.size();
//}
//
//void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags)
//{
//    if (pc != -1) EXPECT_EQ(cpu.factualpc(), pc) << tst;
//    if (sp != -1) EXPECT_EQ(cpu.sp().getvalue(), sp) << tst;
//    if (a != -1) EXPECT_EQ(cpu.a().getvalue(), a) << tst;
//    if (x != -1) EXPECT_EQ(cpu.x().getvalue(), x) << tst;
//    if (y != -1) EXPECT_EQ(cpu.y().getvalue(), y) << tst;
//    if (flags != -1) EXPECT_EQ(cpu.flags().getvalue(), flags) << tst;
//}
//
//void verifyRegisters(cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags)
//{
//    verifyRegisters("", cpu, pc, sp, a, x, y, flags);
//}
//
//int executeTill(cpview::cpu& cpu, uint32_t address, int maxCycles)
//{
//    auto sys = cpu.getsystem();
//    auto cycles = std::max(0ll, cpu.cycles().getvalue());
//
//    sys.stepTillClockedCondition(cpu.clk(), [&]
//        {
//            auto cycles = cpu.cycles().getvalue();
//            auto pc = cpu.factualpc();
//            return (pc == address && cpu.instructionstart()) || cycles > maxCycles;
//        });
//    cycles = cpu.cycles().getvalue() - cycles;
//    return (int)cycles;
//}
//
//int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string code, int maxCycles)
//{
//    auto sys = cpu.getsystem();
//
//    std::string initcode;
//    auto idx = code.find("\n-\n");
//    if (idx != -1)
//    {
//        initcode = code.substr(0, idx);
//        code = code.substr(idx + 3);
//    }
//
//    auto initAddress = assemble(cpu, ram, 0, initcode);
//    auto address = assemble(cpu, ram, initAddress, code);
//
//    auto cycles = RESET_CYCLES;
//    if (initAddress > 4)
//    {
//        cycles = executeTill(cpu, initAddress);
//    }
//
//    executeTill(cpu, address);
//    cycles = cpu.cycles().getvalue() - cycles;
//    return cycles;
//}
