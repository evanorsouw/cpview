
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <cstdlib>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <assembler.h>

#include "cpu.h"
#include "testhelpers.h"
#include "digitalsim.h"

using namespace cpview;

static std::string readFileToString(const std::filesystem::path& p)
{
    std::ifstream f(p);
    if (!f)
        return std::string();
    return std::string((std::istreambuf_iterator<char>(f)), {});
}

static std::string getCPUUCode()
{
    namespace fs = std::filesystem;
    fs::path pwd = fs::current_path();

    // Walk upwards and look for cpu/ucode.json relative to each ancestor
    for (fs::path p = pwd; ; p = p.parent_path())
    {
        fs::path candidate = p / "cpu" / "ucode.json";
        if (fs::exists(candidate))
        {
            auto s = readFileToString(candidate);
            if (!s.empty()) return s;
        }
        if (p == p.root_path()) break;
    }
    return std::string();
}

static cpu createCPUWithIRQ(const sim::wire irq)
{
    sim::system sys = irq.system();
    cpview::cpu cpu(sys, getCPUUCode());

    sim::clock clk(sys, 100);
    sim::input reset(sys, "reset", sim::wirestate::low());

    cpu.setclk(clk);
    cpu.setreset(reset);
    cpu.setirq(irq);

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
    auto sys = cpu.system();
    uint64_t cyclesStart = 0;
    uint64_t cycles = 0;

    auto clk = cpu.clk();
    sys.stepTillClockedCondition(clk, [&]()
        {
            cycles = cpu.cycles().getvalue(-1);
            auto pc = cpu.pc().getvalue(-1);
            auto load = cpu.load();
            if (pc == startAddress)
            {
                cyclesStart = cycles;
            }
            return (pc >= (int)endAddress && cpu.load()) || cycles > 1000;
        });
    return (int)(cycles - cyclesStart);
}

int executeTillEnd(cpview::cpu& cpu, sim::memory& ram, std::string assembly)
{
    auto sys = cpu.system();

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
