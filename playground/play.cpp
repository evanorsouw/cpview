
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <memory>

#include "digitalsim.h"
#include "cpu.h"

using namespace sim;
using namespace cpview;

std::string ashex(sim::vector v)
{
	std::stringstream ss;

	auto nibble = (v.size() + 3) / 4;
	while (nibble-- > 0)
	{
		auto bits = std::min(4u, v.size() - nibble * 4);
		auto value = v.sub(nibble * 4, bits).getvalue();
		if (value.has_value())
		{
			ss << std::hex << std::uppercase << value.value();
		}
		else
		{
			ss << "?";
		}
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

	auto reset = sim::reset(sys, "RESET", 10);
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

	ram.setword(0xFFFC, 0x12, 0x34, 0x10, 0x00);
	ram.setword(0x1000, { 0x02, 0x08, 0x00, 1, 0, 0, 6, -1, -6, 0, 0, 0 });
	ram.setword(0x1234, { 1, 0, 0,0,0,5,0x12,0x34, 3 });

	for (;;)
	{
		std::cout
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
			<< " " << cpu.udecoder()._addrmux.getsel()
			<< std::endl;
		irq = wirestate::high();
		if (cpu.cycles().getvalue<int>().has_value() && cpu.cycles().getvalue<int>() > 0)
		{
			irq = (cpu.cycles().getvalue<int>().value() % 40 == 0) ? wirestate::low() : wirestate::high();
		}
		sys.stepRisingEdges(clk);
	}
}
