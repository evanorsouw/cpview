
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
	//		//sys.stepTillNextRisingEdge(clk);

	//		std::cout << res << clk << " " << asbin(cycles) << " " << cycles.q()[0] << lat.q()[0] << ce << ce2 << " " << std::endl;
	//		//std::cout << clk << pclk << std::endl;
	//		//std::cout << sys.now() << " " << clk << std::endl;
	//	}
	//}


	auto reset = sim::reset(sys, "RESET", 70);
	sim::clock clk(sys, "CLK", 50);
	cpview::cpu cpu(clk, reset, "d:/projects/digitalsim2/microcode.txt");

	cpu.controlstore().dump(std::cout);

	memory ram(sys, "RAM", 16, 8);
	cpu.databus().connect(ram);
	ram.setaddress(cpu.address());
	ram.setdata(cpu.databus());
	ram.setcs(sys.low());
	ram.setwe(lnot(cpu.wr()));
	ram.setoe(lnot(cpu.rd()));

	auto is = 0;
	//ram.setword(is++, 0x10); // mov x, #$10
	//ram.setword(is++, 0x02);
	ram.setword(is++, 0x2C); // jsr [$0123]
	ram.setword(is++, 0x01);
	ram.setword(is++, 0x23); 
	ram.setword(is++, 0x01);
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x00); // RES

	ram.setword(0x123, 0x10);
	ram.setword(0x124, 0x00);
	ram.setword(0x125, 0x13);
	ram.setword(0x126, 0x81);
	ram.setword(0x127, 0x2f);
	ram.setword(0x1000, 0x01);
	ram.setword(0x1001, 0x2e);
	ram.setword(0x1002, 0x02);
	ram.setword(0x1003, 0x46);
	ram.setword(0xa0b7, 0x65);

	auto instructions = cpu.controlstore().instructions();

	for (;;)
	{
		//sys.step(1);
		sys.stepTillNextRisingEdge(clk);
		//sys.stepTillStable();
		//sys.stepTillClockedCondition(clk, [&]() { return cpu.instructionstart(); });

		std::cout
			<< std::setw(8) << std::setfill(' ') << sys.now() << " " << ashex(cpu.cycles()) << " " << reset << ashex(cpu.clk())
			<< " bus@" << ashex(cpu.address()) << ":" << ashex(cpu.databus()) << " rw:" << cpu.rd() << cpu.wr()
			<< " |"
			<< " pc:" << ashex(cpu.pc())
			<< " sp:" << ashex(cpu.sp())
			<< " A:" << ashex(cpu.acc())
			<< " X:" << ashex(cpu.x())
			<< " flags:" << asbin(cpu.flags())
			<< " |"
			<< " alu:" << ashex(cpu.alu())
			<< " tmp1:" << ashex(cpu.tmp1())
			<< " tmp2:" << ashex(cpu.tmp2())
			<< " ctrl:" << ashex(cpu.controlstore().uaddr()) << ":" << asbin(cpu.controlstore().ucode())
			<< std::endl;

		if (cpu.instructionstart())
		{
			auto pc = cpu.address().getvalue();
			auto opcode = ram.getword(pc + 0);
			auto b1 = ram.getword(pc + 1);
			auto b2 = ram.getword(pc + 2);
			auto &ins = instructions[opcode];
			std::cout << " " << std::hex << std::setfill('0') << std::setw(4) << pc << " " << ins.disassemble(b1, b2, pc) << "\n";
		}
	}
}
