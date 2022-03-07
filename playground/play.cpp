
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
	//		//sys.stepRisingEdges(clk);

	//		std::cout << res << clk << " " << asbin(cycles) << " " << cycles.q()[0] << lat.q()[0] << ce << ce2 << " " << std::endl;
	//		//std::cout << clk << pclk << std::endl;
	//		//std::cout << sys.now() << " " << clk << std::endl;
	//	}
	//}


	auto reset = sim::reset(sys, "RESET", 70);
	sim::clock clk(sys, "CLK", 50);
	cpview::cpu cpu(clk, reset);

	cpu.controlstore().dump(std::cout);

	memory ram(sys, "RAM", 16, 8);
	cpu.databus().connect(ram);
	ram.setaddress(cpu.address());
	ram.setdata(cpu.databus());
	ram.setcs(sys.low());
	ram.setwe(lnot(cpu.wr()));
	ram.setoe(lnot(cpu.rd()));

	auto is = 0;
	ram.setword(is++, 0x10);  // mov a, #56
	ram.setword(is++, 56);
	ram.setword(is++, 0x90);  // psh a
	ram.setword(is++, 0x10);  // mov a, #56
	ram.setword(is++, 57);
	ram.setword(is++, 0x90);  // psh a
	ram.setword(is++, 0x10);  // mov a, #58
	ram.setword(is++, 58);
	ram.setword(is++, 0x90);  // psh a
	ram.setword(is++, 0x19);  // mov a, sp+1
	ram.setword(is++, 1);
	ram.setword(is++, 1);
	ram.setword(is++, 1);
	ram.setword(is++, 1);

	ram.setword(0x1234, 0x23);
	ram.setword(0x1235, 0x24);

	ram.setword(0x2324, 0x65);

	auto instructions = cpu.instructions();

	for (;;)
	{
		//sys.step(1);
		sys.stepRisingEdges(clk);
		//sys.stepTillStable();
		//sys.stepTillClockedCondition(clk, [&]() { return cpu.instructionstart(); });

		std::cout
			<< std::setw(8) << std::setfill(' ') << sys.now() << " " << ashex(cpu.cycles()) << " " << reset << ashex(cpu.clk())
			<< " bus@" << ashex(cpu.address()) << ":" << ashex(cpu.databus()) << " rw:" << cpu.rd() << cpu.wr()
			<< " |"
			<< " pc:" << ashex(cpu.pc())
			<< " sp:" << ashex(cpu.sp())
			<< " A:" << ashex(cpu.a())
			<< " X:" << ashex(cpu.x())
			<< " Y:" << ashex(cpu.y())
			<< " flags:" << asbin(cpu.flags())
			<< " |"
			<< " alu:" << ashex(cpu.cin()) << "|" << ashex(cpu.alu()) << "|" << ashex(cpu.cout())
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
			auto it = std::find_if(instructions.begin(), instructions.end(), [=](instruction ins) { return ins.opcode() == opcode; });
			std::cout << " " << std::hex << std::setfill('0') << std::setw(4) << pc << " " << it->disassemble(b1, b2, pc) << "\n";
		}
	}
}
