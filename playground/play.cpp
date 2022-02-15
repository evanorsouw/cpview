
#include <iostream>
#include <iomanip>
#include <sstream>
#include <memory>

#include "digitalsim.h"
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


	{
		auto reset = sim::reset(sys, "RESET", 70);

		sim::clock clk(sys, "CLK", 10);
		dff delayedclk(clk, clk);
		land pclk(clk, lxor(clk, delayedclk));

		sim::clockedlatch cycles("CYCLES", vector(sys, 3), clk);
		sim::adder nextcycle("cycleadd", cycles, vector(sys, 3).setvalue(1));
		sim::mux cyclemux("cyclemux", reset, nextcycle, vector(sys, 3).setvalue(0));
		cycles.setin(cyclemux);

		for (;;)
		{
			sys.step(1);
			//sys.stepTillStableBeforeEdge(clk);

			std::cout << reset << clk << pclk << " " << ashex(cycles) << " " << ashex(cyclemux) << " " << ashex(nextcycle) << " " << std::endl;
			//std::cout << clk << pclk << std::endl;
			//std::cout << sys.now() << " " << clk << std::endl;
		}
	}

	


	auto reset = sim::reset(sys, "RESET", 70);
	sim::clock clk(sys, "CLK", 50);
	cpview::cpu cpu(clk, reset, "d:/projects/digitalsim2/microcode.txt");

	memory ram(sys, "RAM", 16, 8);
	cpu.databus().connect(ram);
//	ram.setaddress(cpu.address());
	ram.setdata(cpu.databus());
	ram.setcs(sys.low());
	ram.setwe(sys.high());
	ram.setoe(lnot(cpu.rd()));

	auto is = 0;
	ram.setword(is++, 0xC0);
	ram.setword(is++, 0x11); // mov X,#60
	ram.setword(is++, 0xFE);
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x03); // jnz #-3
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x01); // NOP
	ram.setword(is++, 0x00); // RES

	ram.setword(0x123, 0x51);
	ram.setword(0xFFFF, 0xDE);

	for (;;)
	{
		sys.step(1);
		//sys.stepTillStableBeforeEdge(clk);

		std::cout
			<< ashex(cpu.cycles()) << " " << reset << ashex(cpu.pclk())
			//<< " address:" << ashex(cpu.address()) << " data:" << ashex(cpu.databus()) << " rw:" << cpu.rd() << cpu.wr() << " res:" << reset << " clk:" << cpu.pclk()[0]
			//<< " uaddr:" << ashex(cpu.uaddr()) << " decode: " << asbin(cpu.controlstore().decoded())
			//<< " seladdr:" << ashex(cpu.controlstore().seladdr())
			//<< " baseaddr:" << ashex(cpu.baseaddress())
			//<< " seladdrinc:" << ashex(cpu.controlstore().seladdrinc())
			//<< " nextadd:" << ashex(cpu.nextadd())
			//<< " nextaddr:" << ashex(cpu.nextaddr())
			//<< " selalua:" << cpu.controlstore().selalua()
			//<< " alua:" << cpu.alua()
			//<< " selalub:" << cpu.controlstore().selalub()
			//<< " alub:" << cpu.alub()
			//<< " func:" << cpu.controlstore().func()
			//<< " alu:" <<asbin(cpu.cin()) << "+" << ashex(cpu.alu()) << "+" << asbin(cpu.cout())
			//<< " aluoe:" << cpu.controlstore().aluoe()
			//<< " acc:" << ashex(cpu.acc())
			//<< " selflgs:" << asbin(cpu.controlstore().selflags())
			//<< " flags:" << asbin(cpu.flags())
			//<< " x:" << ashex(cpu.x())
			//<< " tmph:" << ashex(cpu.tmph())
			//<< " tmpl:" << ashex(cpu.tmpl())
			//<< " pc:" << ashex(cpu.pc())
			//<< " sp:" << ashex(cpu.sp())
			<< std::endl;
	}
}
