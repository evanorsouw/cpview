
#include <iostream>
#include <iomanip>
#include <sstream>
#include <memory>

#include "digitalsim.h"
#include "cpu.h"

using namespace sim;
using namespace cpview;

std::string ashex(sim::vector v)
{
	std::stringstream ss;
	auto nibbles = (v.size() + 3) / 4;
	auto value = v.getvalue();
	if (value == -1)
	{
		for (auto i = 0u; i < nibbles; ++i)
		{
			ss << "?";
		}
	}
	else
	{
		ss << std::hex << std::setw(nibbles) << std::uppercase << std::setfill('0')  << value;
	}
	return ss.str();
}

std::string asbin(sim::vector v)
{
	auto value = v.getvalue();
	std::stringstream ss;
	for (uint32_t i = v.size(); i-- > 0u;)
	{
		ss << v[i];
	}
	return ss.str();
}

int main()
{
	sim::system sys;

	auto reset = sim::reset(sys, "RESET", 50);
	sim::clock clk(sys, "CLK", 20);
	auto irq = sim::input(sys, wirestate::high());

	memory ram(sys, "RAM", 16, 8);

	cpu cpu(sys);
	cpu.reset(reset).irq(irq).clk(clk);

	cpu.databus().connect(ram);
	ram.setaddress(cpu.addrbus());
	ram.setdata(cpu.databus());
	ram.setcs(sys.low());
	ram.setwe(lnot(cpu.wr()));
	ram.setoe(lnot(cpu.rd()));

	ram.setword(0xFFFC, 0x1000, 0x1180);

	for (;;)
	{
		std::cout
			<< cpu.udecoder().clk() << " "
			<< std::setw(6) << std::setfill(' ') << sys.now() << " " << ashex(cpu.cycles()) << " " << reset
			<< irq
			<< cpu.udecoder().cachedirq()
			<< " bus@" << ashex(cpu.addrbus()) << ":" << ashex(cpu.databus()) << " rw:" << cpu.rd() << cpu.wr()
			<< " |"
			<< " pc:" << ashex(cpu.pc())
			<< " sp:" << ashex(cpu.sp())
			<< " X:" << ashex(cpu.x())
			<< " Y:" << ashex(cpu.y())
			<< " B:" << ashex(cpu.b())
			<< " A:" << ashex(cpu.a())
			<< " T:" << ashex(cpu.t())
			<< " flags:"
			<< (cpu.flags()[5].state().isLogicHigh() ? "E" : (cpu.flags()[5].state().isLogicLow() ? "-" : "?"))
			<< (cpu.flags()[4].state().isLogicHigh() ? "I" : (cpu.flags()[4].state().isLogicLow() ? "-" : "?"))
			<< (cpu.flags()[3].state().isLogicHigh() ? "V" : (cpu.flags()[3].state().isLogicLow() ? "-" : "?"))
			<< (cpu.flags()[2].state().isLogicHigh() ? "C" : (cpu.flags()[2].state().isLogicLow() ? "-" : "?"))
			<< (cpu.flags()[1].state().isLogicHigh() ? "Z" : (cpu.flags()[1].state().isLogicLow() ? "-" : "?"))
			<< (cpu.flags()[0].state().isLogicHigh() ? "N" : (cpu.flags()[0].state().isLogicLow() ? "-" : "?"))
			<< " |"
			<< " ALU:" << ashex(cpu.cin()) << "|" << ashex(cpu.alu()) << "|" << ashex(cpu.cout())
			<< " ucode@" << ashex(cpu.udecoder().uaddr()) << ":" << asbin(cpu.udecoder().ucode()) << "=>@" << ashex(cpu.udecoder().uaddrnext())
			<< " " << cpu.udecoder()._addrsel
			<< std::endl;
        sys.stepRisingEdges(clk);
	}
}
