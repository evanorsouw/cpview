
#include "digitalsim.h"

#include "alu.h"
#include "cpu.h"

using namespace sim;

cpview::cpu::cpu(sim::wire clk, sim::wire reset, std::string microfile)
	: sim::part(clk.systemstate(), "")
	, _databus(clk.systemstate(), 8)
	, _memread(sim::system(clk.systemstate()).createwire())
	, _memwrite(sim::system(clk.systemstate()).createwire())
{
	sim::system sys(clk.systemstate());

	dff delayedclk(clk, clk);
	land pclk(clk, lxor(clk, delayedclk));

	clockedlatch cycles("CYCLES", vector(sys, 16), pclk);
	cycles.setin(mux("cyclemux", reset, adder("cycleadd", cycles, vector(sys, 16).setvalue(1)), vector(sys, 16).setvalue(0)));

	//sim::mux ucodeaddress(sys, 14, 1);
	//ucodeaddress.setsel(reset);
	//ucodeaddress.setin(1, vector(sys, 14).setvalue(0));

	//_controlstore = std::make_shared<cpview::controlstore>(ucodeaddress);
	//auto errors = _controlstore->load(microfile);
	//if (!errors.empty())
	//	throw errors;

	//_memread = _controlstore->busrd();
	//_memwrite = sys.low();

	//mux flagsmux("FLAGSMUX", _controlstore->selflags(), _databus.outputs().sub(0, 3), vector(sys, 3));

	//clockedlatch ins("INS", _databus, pclk & _controlstore->enclkins());
	//clockedlatch flagsnz("NZ", flagsmux.q().sub(0,2), pclk & _controlstore->enclknz());
	//clockedlatch flagsc("C", flagsmux.q().sub(0,1), pclk & _controlstore->enclkc());
	//clockedlatch step("STEP", _controlstore->step(), pclk);
	//
	//clockedlatch pc("PC", vector(sys, 16), pclk & _controlstore->enclkpc());
	//clockedlatch sp("SP", vector(sys, 16), pclk & _controlstore->enclksp());
	//clockedlatch tmph("TMPH", _databus, pclk & _controlstore->enclktmph());
	//clockedlatch tmpl("TMPL", _databus, pclk & _controlstore->enclktmpl());
	//clockedlatch x("X", _databus, pclk & _controlstore->enclkx());
	//clockedlatch acc("ACC", _databus, pclk & _controlstore->enclkacc());
	//
	//vector flags = flagsnz.q().append(flagsc.q()).append(vector(sys, 5).setvalue(0));
	//mux muxalua("ALUMUXA", _controlstore->selalua(), {
	//	pc.q().sub(0,8),
	//	pc.q().sub(8,8),
	//	sp.q().sub(0,8),
	//	sp.q().sub(8,8),
	//	tmph, tmpl, x, acc, tmpl, flags
	//	});
	//mux muxalub("ALUMUXB", _controlstore->selalub(), {
	//	vector(sys, 8).setvalue(0),
	//	vector(sys, 8).setvalue(1),
	//	vector(sys, 8).setvalue(255),
	//	_databus
	//	});

	//ucodeaddress.setin(0, ins.q().append(flags.sub(0,3)).append(step.q()));

	//cpview::alu alu("ALU", muxalua, muxalub, flagsc.q()[0], _controlstore->func());
	//driver aludriver("ALUDRV", alu.q());
	//aludriver.setoe(_controlstore->aluoe());
	//_databus.connect(aludriver);

	//flagsmux.setin(1, vector(alu.cout(), lnor(_databus), _databus.outputs()[7]));

	//mux baseaddress("BASEADDR", _controlstore->seladdr(), { pc, sp, tmpl.q().append(tmph.q()) });
	//mux muxnextadd("NEXTADD", _controlstore->seladdrinc(), {
	//	vector(sys,16).setvalue(0),
	//	vector(sys,16).setvalue(1),
	//	vector(sys,16).setvalue(-1),
	//	muxalua.q().signextend(16)
	//	});
	//adder nextaddress("NEXTADDR", baseaddress, muxnextadd);
	//adder sysaddress("ADDRESS", baseaddress, muxalua.q().append(8));

	//pc.setin(nextaddress);
	//sp.setin(nextaddress);

	_vectors.push_back(vector(pclk));
	_vectors.push_back(cycles);
	//_vectors.push_back(sysaddress);
	//_vectors.push_back(baseaddress);
	//_vectors.push_back(muxnextadd);
	//_vectors.push_back(nextaddress);
	//_vectors.push_back(muxalua);
	//_vectors.push_back(muxalub);
	//_vectors.push_back(alu.q());
	//_vectors.push_back(flags.sub(2,1));
	//_vectors.push_back(alu.cout());
	//_vectors.push_back(pc);
	//_vectors.push_back(sp);
	//_vectors.push_back(tmph);
	//_vectors.push_back(tmpl);
	//_vectors.push_back(x);
	//_vectors.push_back(acc);
	//_vectors.push_back(flags);
	//_vectors.push_back(ins);
	//_vectors.push_back(step);
	//_vectors.push_back(ucodeaddress);
}