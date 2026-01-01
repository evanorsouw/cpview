
#include "digitalsim.h"

#include "alu.h"
#include "cpu.h"
#include "cpu_ucode.h"
#include "conditionstore.h"

using namespace sim;


cpview::cpu::cpu(const sim::system& sys)
	: part(sys, "", "cpu")
	, _addrbus(sys)
	, _udecoder(sys)
	, _databus(sys, "databus", 8)
	, _rd(createwire())
	, _wr(createwire())
{
	buildCPULogic();
	addUCode();
}

void cpview::cpu::buildCPULogic()
{
	_udecoder.setdatabus(_databus);

	auto reset = _udecoder.reset();
	auto clk = _udecoder.clk();
	auto irq = _udecoder.irq();
	auto sys = getsystem();

	_rd = _udecoder.busrd();
	_wr = _udecoder.buswr();

	clockedlatch cycles("CYCLES", vector(sys, 16), clk);
	cycles.setin(mux("CYCLEMUX", reset, vector(sys, 16).setvalue(0), adder("CYCLEADD", cycles, vector(sys, 16).setvalue(1))));

	auto zero8 = sim::vector::fromLiteral(sys, 8, 0);

	mux srcxh("MUXSRCXH", _udecoder.srcxh(), 8);
	mux srcxl("MUXSRCXL", _udecoder.srcxl(), 8);
	mux srcah("MUXSRCAH", _udecoder.srcah(), 8);
	mux srcal("MUXSRCAL", _udecoder.srcal(), 8);
	adder nextaddr(sys, 16);

	clockedlatch pc("PC", nextaddr, clockenable(clk, _udecoder.enclkpc()));
	clockedlatch sp("SP", nextaddr, clockenable(clk, _udecoder.enclksp()));
	clockedlatch xh("XH", srcxh, clockenable(clk, _udecoder.enclkxh()));
	clockedlatch xl("XL", srcxl, clockenable(clk, _udecoder.enclkxl()));
	clockedlatch yh("YH", srcxh, clockenable(clk, _udecoder.enclkyh()));
	clockedlatch yl("YL", srcxl, clockenable(clk, _udecoder.enclkyl()));
	clockedlatch a("A", srcal, clockenable(clk, _udecoder.enclka()));
	clockedlatch b("B", srcah, clockenable(clk, _udecoder.enclkb()));
	clockedlatch th("TH", srcah, clockenable(clk, _udecoder.enclkth()));
	clockedlatch tl("TL", srcal, clockenable(clk, _udecoder.enclktl()));

	auto x = xl.append(xh);
	auto y = yl.append(yh);
	auto t = tl.append(th);

	mux flagsmux("FLAGSMUX", _udecoder.srcf(), 8);
	clockedlatch flagsnz("NZ", flagsmux.q().sub(0, 2), clockenable(clk, _udecoder.enclknz()));
	clockedlatch flagsc("C", flagsmux.q().sub(2, 1), clockenable(clk, _udecoder.enclkc()));
	clockedlatch flagsv("V", flagsmux.q().sub(3, 1), clockenable(clk, _udecoder.enclkv()));
	
	mux emux("EMUX", _udecoder.srcf(), { _databus[5], _udecoder.clrirq() });
	jkff flagse(clockenable(clk, _udecoder.enclke()), !emux.q()[0], emux.q()[0]);

	vector flags = flagsnz.q().append(flagsc).append(flagsv).append(_udecoder.cachedirq()).append(flagse).append(vector::fromLiteral(sys, 2, 0));
	_udecoder.setflags(flags);

	mux muxalul("ALUMUXL", _udecoder.alul(), {
		pc.q().sub(8,8),
		pc.q().sub(0,8),
		sp.q().sub(8,8), 
		sp.q().sub(0,8), 
		xh, xl, yh, yl, a, b, flags
	});
	mux muxalur("ALUMUXR", _udecoder.alur(), {
		_databus,
		vector::fromLiteral(sys, 8, 0),
		vector::fromLiteral(sys, 8, 1),
		vector::fromLiteral(sys, 8, 255)
	});

	mux alucin("ALUCIN", _udecoder.carry(), { low(), high(), flagsc.q() });

	cpview::alu alu("ALU", muxalul, muxalur, alucin.q()[0], _udecoder.func());
	driver aludriver("ALUDRV", alu);
	aludriver.setoe(_udecoder.aluoe());
	_databus.connect(aludriver);

	mux nextadd("NEXTADD", _udecoder.addrinc(), {
		vector::fromLiteral(sys, 8, 0),
		vector::fromLiteral(sys, 8, 1),
		vector::fromLiteral(sys, 8, 2),
		vector::fromLiteral(sys, 8, -1),
		vector::fromLiteral(sys, 8, -2),
		_databus
	});
	mux baseaddr("BASEADDR", _udecoder.addr(), { pc, sp, x, y, t, vector::fromLiteral(sys,16,0xFFFE) });
	nextaddr.seta(baseaddr).setb(nextadd.q().signextend(16));
	mux addroff("ADDROFF", _udecoder.addroff(), {
		vector::fromLiteral(sys,16, 0),
		vector::fromLiteral(sys,16, 1),
		vector::fromLiteral(sys,16, 2),
		vector::fromLiteral(sys,16, -1),
		vector::fromLiteral(sys,16, -2),
		a.append(vector::fromLiteral(sys,8, 0)),
		b.append(vector::fromLiteral(sys,8, 0)),
		x,
		y
	});
	_addrbus = adder("ADDADR", baseaddr, addroff);

	auto nextaddrh = nextaddr.q().sub(8, 8);
	auto nextaddrl = nextaddr.q().sub(0, 8);
	srcxh.setin({ nextaddrh, _databus, alu });
	srcxl.setin({ nextaddrl, _databus, alu });
	srcah.setin({ nextaddrh, _databus, alu });
	srcal.setin({ nextaddrl, _databus, alu });

	flagsmux.setin({
		lnot(lor(alu))			// Z
		.append(alu.q()[7])		// N
		.append(alu.cout())		// C
		.append(alu.vout())     // V
		.signextend(8),
		_databus
		});

	_internals.push_back(cycles);
	_internals.push_back(baseaddr);
	_internals.push_back(nextadd);
	_internals.push_back(nextaddr);
	_internals.push_back(addroff);
	_internals.push_back(muxalul);
	_internals.push_back(muxalur);
	_internals.push_back(alu);
	_internals.push_back(alucin);
	_internals.push_back(alu.cout());
	_internals.push_back(alu.vout());
	_internals.push_back(pc);
	_internals.push_back(sp);
	_internals.push_back(t);
	_internals.push_back(x);
	_internals.push_back(y);
	_internals.push_back(a);
	_internals.push_back(b);
	_internals.push_back(flags);
}

void cpview::cpu::addUCode()
{
	_udecoder.addUcodeAddress(cpview::ucode_reset(), 0);
	_udecoder.addUcodeAddress(cpview::ucode_irq(), 16);
	_udecoder.addUcodeOpcode(cpview::ucode_nop(), 0x00);
	_udecoder.addUcodeOpcode(cpview::ucode_see(), 0x01);
	_udecoder.addUcodeOpcode(cpview::ucode_mov_sp_immediate(), 0x02);
	_udecoder.addUcodeOpcode(cpview::ucode_rti(), 0x03);
}

