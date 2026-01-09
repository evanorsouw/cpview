
#include <algorithm>
#include <fstream>
#include <filesystem>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <assembler.h>

#include "cpu.h"
#include "cpu_test.h"
#include "digitalsim.h"

using namespace cpview;

static std::string getCPUUCode()
{
    auto pwd = std::filesystem::current_path();
    std::string ucode_filename = "../../../../../cpu/ucode.json";
    std::ifstream uf(ucode_filename);
    return std::string((std::istreambuf_iterator<char>(uf)), {});
}

static cpu createCPUWithIRQ(const sim::wire irq)
{
    sim::system sys = irq.getsystem();
    cpview::cpu cpu(sys, getCPUUCode());

    sim::clock clk(sys, 100);
    sim::input reset(sys, "reset", sim::wirestate::low());

    cpu.clk(clk);
    cpu.reset(reset);
    cpu.irq(irq);

    sys.stepRisingEdges(clk, 1);
    reset = sim::wirestate::high();

    return cpu;
}

cpu createCPU(const sim::input& irq)
{
    return createCPUWithIRQ(irq);
}

cpview::cpu createCPU()
{
    sim::system sys;
    return createCPUWithIRQ(sys.high());
}

template<typename T> 
T get_value(sim::vector v)
{
    auto value = v.getvalue();
    if (!value.has_value())
        return (T)-1;
    return (T)value.value();
}

void verifyRegisters(const char* tst, cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags)
{
    if (pc != -1) EXPECT_EQ(get_value<uint16_t>(cpu.pc()), pc) << tst;
    if (sp != -1) EXPECT_EQ(get_value<uint16_t>(cpu.sp()), sp) << tst;
    if (a != -1) EXPECT_EQ(get_value<uint8_t>(cpu.a()), a) << tst;
    if (x != -1) EXPECT_EQ(get_value<uint16_t>(cpu.x()), x) << tst;
    if (y != -1) EXPECT_EQ(get_value<uint16_t>(cpu.y()), y) << tst;
    if (flags != -1) EXPECT_EQ(get_value<uint8_t>(cpu.flags()), flags) << tst;
}

void verifyRegisters(cpview::cpu& cpu, int pc, int sp, int a, int x, int y, int flags)
{
    verifyRegisters("", cpu, pc, sp, a, x, y, flags);
}

int executeTill(cpview::cpu& cpu, uint32_t startAddress, uint32_t endAddress)
{
    auto sys = cpu.getsystem();
    uint64_t cyclesStart = 0;
    uint64_t cycles = 0;

    auto clk = cpu.clk();
    sys.stepTillClockedCondition(clk, [&]()
        {
            cycles = (uint64_t)(cpu.cycles().getvalue().value());
            auto opc = cpu.pc().getvalue();
            auto pc = (uint64_t)(opc.has_value() ? opc.value() : sim::uint128_t(-1));
            if (pc == startAddress)
            {
                cyclesStart = cycles;
            }
            return (pc == endAddress && cpu.load()) || cycles > 1000;
        });
    return (int)(cycles - cyclesStart);
}

int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string assembly)
{
    auto sys = cpu.getsystem();

    ram.setaddress(cpu.addrbus());
    ram.setdata(cpu.databus());
    cpu.databus().connect(ram);
    ram.setcs(sys.low());
    ram.setoe(!cpu.rd());
    ram.setwe(!cpu.wr());

    assembler::Assembler assembler(getCPUUCode());
    if (!assembler.assemble(assembly))
    {
        EXPECT_STREQ("assembly","not ok") << "failure:` " << assembler.errormsg() << "\n";
    }
    uint32_t startAddress = 0;
    uint32_t endAddress = 0;
    for (auto& section : assembler.sections())
    {
        startAddress = (uint32_t)section.offset();
        endAddress = startAddress;
        std::for_each(section.data().begin(), section.data().end(), [&](uint8_t b) {
            ram.setword(endAddress++, b);
        });
    }

    return executeTill(cpu, startAddress, endAddress);
}
