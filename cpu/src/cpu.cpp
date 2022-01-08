
#include "digitalsim.h"

#include "alu.h"
#include "cpu.h"
#include "microcode.h"

sim::cpu::cpu(wire clk)
	: part(clk.systemstate(), "")
	, _databus(clk.systemstate(), 8)
	, _memread(system(clk.systemstate()).createwire())
	, _memwrite(system(clk.systemstate()).createwire())
{
	system sys(clk.systemstate());

	vector seladdr(sys, 2);
	vector seladd1(sys, 2);
	vector seladd2(sys, 2);
	wire selalua = sys.undefined();
	vector selalub = vector(sys, 2);

	vector func(sys, 4);
	wire aluoe = sys.undefined();

	wire enclkpc = sys.createwire();
	wire enclksp = sys.createwire();
	wire enclktmpl = sys.createwire();
	wire enclktmph = sys.createwire();
	wire enclkx = sys.createwire();
	wire enclka = sys.createwire();
	wire enclkins = sys.createwire();

	wire cin = sys.createwire();

	vector lit0 = vector(sys, 8).setvalue(0);
	vector lit1 = vector(sys, 8).setvalue(1);
	vector lit255 = vector(sys, 8).setvalue(255);

	sim::clockedlatch pc("PC", 16, clk & enclkpc);
	sim::clockedlatch sp("SP", 16, clk & enclksp);
	sim::clockedlatch tmph("TMPH", _databus, clk & enclktmpl);
	sim::clockedlatch tmpl("TMPL", _databus, clk & enclktmph);
	sim::clockedlatch x("X", _databus, clk & enclkx);
	sim::clockedlatch accu("A", _databus, clk & enclka);
	sim::clockedlatch ins("INS", _databus, clk & enclkins);

	sim::mux addrmux(seladdr, sp, pc, tmpl.q().append(tmph.q()));
	sim::mux add1mux(seladd1, lit0, tmpl, x);
	sim::mux add2mux(seladd2, lit0, lit1, lit255);
	sim::mux aluamux(selalua, x, accu);
	sim::mux alubmux(selalub, _databus, lit0, lit1, lit255);

	sim::adder adder1(addrmux, add1mux.q().signextend(16));
	sim::adder adder2(addrmux, add2mux.q().signextend(16));

	pc.setin(adder2.q());
	sp.setin(adder2.q());

	sim::alu alu(aluamux, alubmux, cin, func);
	_databus.connect(sim::driver(alu.q()).setoe(aluoe));

	sim::microcode rom(ins);
	seladdr = rom.seladdr();
	seladd1 = rom.seladd1();
	seladd2 = rom.seladd2();
	selalua = rom.selalua();
	selalub = rom.selalub();
	func = rom.func();
	aluoe = rom.aluoe();
	enclkpc = rom.enclkpc();
	enclksp = rom.enclksp();
	enclktmpl = rom.enclktmpl();
	enclktmph = rom.enclktmph();
	enclkx = rom.enclkx();
	enclka = rom.enclka();
	enclkins = rom.enclkins();

	_vectors.push_back(adder1.q());
	_vectors.push_back(x.q());
	_vectors.push_back(accu.q());
	_vectors.push_back(pc);
	_vectors.push_back(sp);
	_vectors.push_back(tmpl);
	_vectors.push_back(tmph);
	_vectors.push_back(alu.q());
}
