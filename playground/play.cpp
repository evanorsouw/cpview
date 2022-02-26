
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
	ram.setwe(sys.high());
	ram.setoe(lnot(cpu.rd()));

	auto is = 0;
	ram.setword(is++, 0x03); // mov X,#F9
	ram.setword(is++, 0xF9);
	ram.setword(is++, 0x02); // inc X
	ram.setword(is++, 0x10); // jnz -2
	ram.setword(is++, 0xFE); 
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
		//sys.step(1);
		//sys.stepTillStable();
		sys.stepTillNextRisingEdge(clk);
		//sys.stepTillClockedCondition(clk, [&]() { return cpu.step().getvalue() == 0; });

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
			<< " tmph:" << ashex(cpu.tmph())
			<< " tmpl:" << ashex(cpu.tmpl())
			<< " ctrl:" << ashex(cpu.controlstore().uaddr()) << ":" << asbin(cpu.controlstore().ucode())
			<< std::endl;
		//std::cout
		//	<< " seladdr:" << ashex(cpu.controlstore().seladdr())
		//	<< " baseaddr:" << ashex(cpu.baseaddress())
		//	<< " seladdrinc:" << ashex(cpu.controlstore().seladdrinc())
		//	<< " nextadd:" << ashex(cpu.nextadd())
		//	<< " nextaddr:" << ashex(cpu.nextaddr())
		//	<< " seladdroff:" << ashex(cpu.controlstore().seladdroff())
		//	<< " selalua:" << cpu.controlstore().selalua()
		//	<< " alua:" << cpu.alua()
		//	<< " selalub:" << cpu.controlstore().selalub()
		//	<< " alub:" << cpu.alub()
		//	<< " func:" << cpu.controlstore().func()
		//	<< " alu:" <<asbin(cpu.cin()) << "|" << ashex(cpu.alu()) << "|" << asbin(cpu.cout())
		//	<< " aluoe:" << cpu.controlstore().aluoe()
		//	<< " selflgs:" << asbin(cpu.controlstore().selflags())
		//	<< std::endl;
		//std::cout << "        "
		//	<< " ins:" << cpu.controlstore().enclkins()
		//	<< " acc:" << cpu.controlstore().enclkacc()
		//	<< " x:" << cpu.controlstore().enclkx()
		//	<< " nz:" << cpu.controlstore().enclknz()
		//	<< " c:" << cpu.controlstore().enclkc()
		//	<< " pc:" << cpu.controlstore().enclkpc()
		//	<< " sp:" << cpu.controlstore().enclksp()
		//	<< " tmph:" << cpu.controlstore().enclktmph()
		//	<< " tmpl:" << cpu.controlstore().enclktmpl()
		//	<< std::endl;
	}
}
