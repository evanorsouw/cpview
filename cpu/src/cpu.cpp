
#include "digitalsim.h"

#include "alu.h"
#include "cpu.h"

using namespace sim;

cpview::cpu::cpu(const wire &clk, const wire &reset, const std::string &microfile)
	: part(clk.getsystem(), "cpu", "")
	, _databus(clk.getsystem(), "databus", 8)
	, _memread(clk.getsystem().createwire())
	, _memwrite(clk.getsystem().createwire())
{
	sim::system sys(clk.getsystem());

	_controlstore = std::make_shared<cpview::controlstore>(reset, clk);
	auto errors = _controlstore->load(microfile);
	if (!errors.empty())
		throw errors;

	clockedlatch cycles("CYCLES", vector(sys, 16), clk);
	cycles.setin(mux("cyclemux", reset, vector(sys, 16).setvalue(0), adder("cycleadd", cycles, vector(sys, 16).setvalue(1))));

	mux flagsmux("FLAGSMUX", _controlstore->selflags(), _databus.outputs().sub(0, 3), vector(sys, 3));
	clockedlatch flagsnz("NZ", flagsmux.q().sub(0, 2), clockenable(clk, _controlstore->enclknz()));
	clockedlatch flagsc("C", flagsmux.q().sub(0, 1), clockenable(clk, _controlstore->enclkc()));

	_controlstore->setopcode(_databus, flagsnz.q().append(flagsc.q()));

	_memread = _controlstore->busrd();
	_memwrite = _controlstore->buswr();

	clockedlatch pc("PC", vector(sys, 16), clockenable(clk, _controlstore->enclkpc()));
	clockedlatch sp("SP", vector(sys, 16), clockenable(clk, _controlstore->enclksp()));
	clockedlatch tmp1("TMP1", vector(sys,16), clockenable(clk, _controlstore->enclktmp1()));
	clockedlatch tmp2h("TMP2H", _databus, clockenable(clk, _controlstore->enclktmp2h()));
	clockedlatch tmp2l("TMP2l", _databus, clockenable(clk, _controlstore->enclktmp2l()));
	clockedlatch x("X", _databus, clockenable(clk, _controlstore->enclkx()));
	clockedlatch acc("ACC", _databus, clockenable(clk, _controlstore->enclka()));
	
	vector flags = flagsnz.q().append(flagsc.q()).append(vector(sys, 5).setvalue(0));
	mux muxalua("ALUMUXA", _controlstore->selalua(), {
		pc.q().sub(0,8),
		pc.q().sub(8,8),
		sp.q().sub(0,8),
		sp.q().sub(8,8),
		x, acc, flags, tmp2l
		});
	mux muxalub("ALUMUXB", _controlstore->selalub(), {
		vector(sys, 8).setvalue(0),
		vector(sys, 8).setvalue(1),
		vector(sys, 8).setvalue(255),
		_databus
		});

	mux alucarry(_controlstore->selcarry(), {sys.low(), sys.high(), flags[2]});
	cpview::alu alu("ALU", muxalua, muxalub, alucarry.q()[0], _controlstore->func());
	driver aludriver("ALUDRV", alu.q());
	aludriver.setoe(_controlstore->aluoe());
	_databus.connect(aludriver);

	flagsmux.setin(1, vector(alu.cout(), lnor(_databus), _databus.outputs()[7]));

	mux baseaddress("BASEADDR", _controlstore->seladdr(), { pc, sp, tmp1, tmp2l.q().append(tmp2h.q()) });
	mux muxnextadd("NEXTADD", _controlstore->seladdrinc(), {
		vector(sys,16).setvalue(0),
		vector(sys,16).setvalue(1),
		vector(sys,16).setvalue(-1),
		_databus.outputs().signextend(16)
		});
	adder nextaddress("NEXTADDR", baseaddress, muxnextadd);

	mux muxaddroffset("OFFADD", _controlstore->seladdroff(), { vector(sys, 8).setvalue(0), vector(sys, 8).setvalue(1), x });
	adder sysaddress("ADDRESS", baseaddress, muxaddroffset.q().append(8));

	pc.setin(nextaddress);
	sp.setin(nextaddress);
	tmp1.setin(nextaddress);

	_vectors.push_back(vector(clk));
	_vectors.push_back(cycles);
	_vectors.push_back(sysaddress);
	_vectors.push_back(baseaddress);
	_vectors.push_back(muxnextadd);
	_vectors.push_back(nextaddress);
	_vectors.push_back(muxaddroffset);
	_vectors.push_back(muxalua);
	_vectors.push_back(muxalub);
	_vectors.push_back(alu.q());
	_vectors.push_back(flags.sub(2,1));
	_vectors.push_back(alu.cout());
	_vectors.push_back(pc);
	_vectors.push_back(sp);
	_vectors.push_back(tmp1);
	_vectors.push_back(tmp2l.q().append(tmp2h));
	_vectors.push_back(x);
	_vectors.push_back(acc);
	_vectors.push_back(flags);
}