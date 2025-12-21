
#include <iostream>
#include <iomanip>
#include <sstream>
#include <memory>

#include "digitalsim.h"
#include "instruction.h"
#include "cpu.h"
#include "controlstore.h"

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
	lnand a1(sys, 2);
	lnand a2(sys, 2);
	a1.setinputs(a2, sys.high());
	a2.setinputs(a1, sys.high());

	for (;;)
	{
		sys.step(1);
		std::cout << "a1=" << a1 << ", a2=" << a2 << "\n";
	}


	//{
	//	sim::clock clk(sys, "CLK", 20);

	//	sim::reset res(sys, 13);
	//	sim::mux cyclemux(res, vector(sys, 3).setvalue(0), vector(sys, 3));
	//	sim::clockedlatch cycles("CYCLES", cyclemux, clk);
	//	sim::adder nextcycle("cycleadd", cycles, vector(sys, 3).setvalue(1));
	//	cyclemux.setin(1, nextcycle);

	//	sim::gatedlatch lat(cyclemux.q().sub(0,1), sim::lnot(clk), sys.low());
	//	auto ce = sim::land(lat.q()[0], clk);

	//	clockenable ce2(clk, cyclemux.q()[0]);


	//	for (;;)
	//	{
	//		sys.step(1);
	//		//sys.stepRisingEdges(clk);

	//		std::cout << res << clk << " " << asbin(cycles) << " " << cycles.q()[0] << lat.q()[0] << ce << ce2 << " " << std::endl;
	//		//std::cout << clk << pclk << std::endl;
	//		//std::cout << sys.now() << " " << clk << std::endl;
	//	}
	//}


	auto reset = sim::reset(sys, "RESET", 70);
	sim::clock clk(sys, "CLK", 50);
	auto irq = sim::input(sys, wirestate::high());
	cpview::cpu cpu(clk, reset, irq);

	//cpu.controlstore().dump(std::cout);

	memory ram(sys, "RAM", 16, 8);
	cpu.databus().connect(ram);
	ram.setaddress(cpu.address());
	ram.setdata(cpu.databus());
	ram.setcs(sys.low());
	ram.setwe(lnot(cpu.wr()));
	ram.setoe(lnot(cpu.rd()));

	auto bytes = cpu.assemble(0, 
		".byte 0\n"
		".byte 4\n"
		".byte 0\n"
		".byte 4\n"
		"mov $1001,$5678\n");
	for (unsigned i=0; i<bytes.size(); ++i)
	{
		ram.setword(i, bytes[i]);
	}

	auto instructions = cpu.instructions();

	for (;;)
	{
		sys.step(1);
		sys.stepRisingEdges(clk);
		//sys.stepTillStable();
		//sys.stepTillClockedCondition(clk, [&]() { return cpu.instructionstart(); });

		auto cycles = cpu.cycles().getvalue() % 100;
		if (cycles > 50)
			irq = wirestate::low();
		else
			irq = wirestate::high();

		std::cout
			<< std::setw(8) << std::setfill(' ') << sys.now() << " " << ashex(cpu.cycles()) << " " << reset << ashex(cpu.clk())
			<< irq
			<< cpu.controlstore().cachedirq()
			<< cpu.controlstore().nextirq()
			<< " bus@" << ashex(cpu.address()) << ":" << ashex(cpu.databus()) << " rw:" << cpu.rd() << cpu.wr()
			<< " |"
			<< " pc:" << ashex(cpu.pc())
			<< " sp:" << ashex(cpu.sp())
			<< " A:" << ashex(cpu.a())
			<< " X:" << ashex(cpu.x())
			<< " Y:" << ashex(cpu.y())
			<< " flags:"
			<< (cpu.flags()[3].state().isLogicHigh() ? "I" : "-")
			<< (cpu.flags()[2].state().isLogicHigh() ? "C" : "-")
			<< (cpu.flags()[1].state().isLogicHigh() ? "Z" : "-")
			<< (cpu.flags()[0].state().isLogicHigh() ? "N" : "-")
			<< " |"
			<< " ALU:" << ashex(cpu.cin()) << "|" << ashex(cpu.alu()) << "|" << ashex(cpu.cout())
			<< " T1:" << ashex(cpu.tmp1())
			<< " T2:" << ashex(cpu.tmp2())
			<< " ctrl:" << ashex(cpu.controlstore().uaddr()) << ":" << asbin(cpu.controlstore().ucode())
			<< " ram@1000: " << std::hex << std::setfill('0') << std::setw(2) << ram.getword(0x1000) << " " << std::setw(2) << ram.getword(0x1001)
			<< " " << std::setw(2) << ram.getword(0x1002) << " " << std::setw(2) << ram.getword(0x1003)
			<< std::endl;

		if (cpu.instructionstart())
		{
			if (cpu.controlstore().nextirq().state().isLogicHigh())
			{
				std::cout << " HIR - interrupt\n";
			}
			else
			{
				auto pc = cpu.address().getvalue();
				auto opcode = ram.getword(pc + 0);
				auto it = std::find_if(instructions.begin(), instructions.end(), [=](instruction ins) { return ins.opcode() == opcode; });
				std::cout << " " << std::hex << std::setfill('0') << std::setw(4) << pc << " " << it->disassemble(pc, [&ram](uint16_t addr) { return ram.getword(addr); }) << "\n";
			}
		}
	}
}
