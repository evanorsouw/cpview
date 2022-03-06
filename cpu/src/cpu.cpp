
#include "digitalsim.h"

#include "alu.h"
#include "cpu.h"
#include "opcodes/opcodes.h"

using namespace sim;

cpview::cpu::cpu(const wire &clk, const wire &reset)
	: part(clk.getsystem(), "cpu", "")
	, _clk(clk)
	, _databus(clk.getsystem(), "databus", 8)
	, _memread(clk.getsystem().createwire())
	, _memwrite(clk.getsystem().createwire())
{
	sim::system sys(clk.getsystem());

	_controlstore = std::make_shared<cpview::controlstore>(reset, clk);

	addInstructions();

	clockedlatch cycles("CYCLES", vector(sys, 16), clk);
	cycles.setin(mux("cyclemux", reset, vector(sys, 16).setvalue(0), adder("cycleadd", cycles, vector(sys, 16).setvalue(1))));

	mux flagsmux("FLAGSMUX", _controlstore->selflags(), _databus.outputs().sub(0, 3), vector(sys, 3));
	clockedlatch flagsnz("NZ", flagsmux.q().sub(0, 2), clockenable(clk, _controlstore->enclknz()));
	clockedlatch flagsc("C", flagsmux.q().sub(2, 1), clockenable(clk, _controlstore->enclkc()));

	_controlstore->setopcode(_databus, flagsnz.q().append(flagsc.q()));

	_memread = _controlstore->busrd();
	_memwrite = _controlstore->buswr();

	clockedlatch pc("PC", vector(sys, 16), clockenable(clk, _controlstore->enclkpc()));
	clockedlatch sp("SP", vector(sys, 16), clockenable(clk, _controlstore->enclksp()));
	clockedlatch tmp1("TMP1", vector(sys,16), clockenable(clk, _controlstore->enclktmp1()));
	clockedlatch tmp2h("TMP2H", _databus, clockenable(clk, _controlstore->enclktmp2h()));
	clockedlatch tmp2l("TMP2l", _databus, clockenable(clk, _controlstore->enclktmp2l()));
	clockedlatch acc("ACC", _databus, clockenable(clk, _controlstore->enclka()));
	clockedlatch x("X", _databus, clockenable(clk, _controlstore->enclkx()));
	clockedlatch y("Y", _databus, clockenable(clk, _controlstore->enclky()));
	
	vector flags = flagsnz.q().append(flagsc.q()).append(vector(sys, 5).setvalue(0));
	mux muxalua("ALUMUXA", _controlstore->selalua(), {
		pc.q().sub(0,8),
		pc.q().sub(8,8),
		sp.q().sub(0,8),
		sp.q().sub(8,8),
		acc, x, y, flags/*, tmp2l */
		});
	mux muxalub("ALUMUXB", _controlstore->selalub(), {
		vector(sys, 8).setvalue(0),
		vector(sys, 8).setvalue(1),
		vector(sys, 8).setvalue(255),
		_databus
		});

	mux alucin("alucin", _controlstore->selcarry(), {sys.low(), sys.high(), flags[2]});

	cpview::alu alu("ALU", muxalua, muxalub, alucin.q()[0], _controlstore->func());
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

	mux muxaddroffset("OFFADD", _controlstore->seladdroff(), { vector(sys, 8).setvalue(0), vector(sys, 8).setvalue(1), x, y });
	adder sysaddress("ADDRESS", baseaddress, muxaddroffset.q().append(8));

	pc.setin(nextaddress);
	sp.setin(nextaddress);
	tmp1.setin(nextaddress);

	_vectors.push_back(cycles);
	_vectors.push_back(sysaddress);
	_vectors.push_back(baseaddress);
	_vectors.push_back(muxnextadd);
	_vectors.push_back(nextaddress);
	_vectors.push_back(muxaddroffset);
	_vectors.push_back(muxalua);
	_vectors.push_back(muxalub);
	_vectors.push_back(alu.q());
	_vectors.push_back(alucin.q());
	_vectors.push_back(alu.cout());
	_vectors.push_back(pc);
	_vectors.push_back(sp);
	_vectors.push_back(tmp1);
	_vectors.push_back(tmp2l.q().append(tmp2h));
	_vectors.push_back(acc);
	_vectors.push_back(x);
	_vectors.push_back(y);
	_vectors.push_back(flags);
}

const std::vector<cpview::instruction> cpview::cpu::instructions() const
{
	std::vector<instruction> instructions;
	for (auto it = _instructions.begin(); it != _instructions.end(); ++it)
	{
		instructions.push_back(it->second);
	}
	return instructions;
}

const cpview::instruction& cpview::cpu::getInstruction(int opcode) const
{
	auto it = _instructions.find(opcode);
	if (it == _instructions.end())
		throw std::exception((std::string("opcode='") + std::to_string(opcode) + "' is unknown").c_str());
	return it->second;
}

const cpview::instruction& cpview::cpu::getInstruction(const std::string& code) const
{
	auto bytes = assemble(0, code);
	if (bytes.empty())
		throw std::exception("cannot assemble provided code into valid instruction");
	return getInstruction(bytes[0]);
}

std::vector<uint8_t> cpview::cpu::assemble(uint16_t base, const std::string& code) const
{
	return instruction::assemble(base, code, instructions());
}

void cpview::cpu::cpu::addInstructions()
{
	addInstruction(opcode_res(0x00));
	addInstruction(opcode_nop(0x01));
	addInstruction(opcode_sec(0x02));
	addInstruction(opcode_clc(0x03));
	addInstruction(opcode_mov_x_imm(0x04));
	addInstruction(opcode_mov_y_imm(0x05));
	addInstruction(opcode_mov_a_imm(0x10));
	addInstruction(opcode_mov_a_abs(0x11));
	addInstruction(opcode_mov_a_idx(0x12));
	addInstruction(opcode_mov_a_idy(0x13));
	addInstruction(opcode_mov_a_ind(0x14));
	addInstruction(opcode_mov_a_indidx(0x15));
	addInstruction(opcode_mov_a_indidy(0x16));
	addInstruction(opcode_mov_a_idxind(0x17));
	addInstruction(opcode_mov_a_idyind(0x18));

	addInstruction(opcode_jnc(0x80));
	addInstruction(opcode_jns(0x81));
	addInstruction(opcode_jzc(0x82));
	addInstruction(opcode_jzs(0x83));
	addInstruction(opcode_jcc(0x84));
	addInstruction(opcode_jcs(0x85));
	addInstruction(opcode_jmp_abs(0x87));
	addInstruction(opcode_jmp_ind(0x88));
	addInstruction(opcode_jsr_abs(0x89));
	addInstruction(opcode_jsr_ind(0x8A));
	addInstruction(opcode_jir_abs(0x8B));
	addInstruction(opcode_ret(0x8C));
	addInstruction(opcode_rti(0x8D));
	addInstruction(opcode_psh_a(0x90));
	addInstruction(opcode_psh_x(0x91));
	addInstruction(opcode_psh_y(0x92));
	addInstruction(opcode_psh_flags(0x93));
	addInstruction(opcode_pop_a(0x94));
	addInstruction(opcode_pop_x(0x95));
	addInstruction(opcode_pop_y(0x96));
	addInstruction(opcode_pop_flags(0x97));
}

void cpview::cpu::addInstruction(const instruction& instruction)
{
	if (_instructions.find(instruction.opcode()) != _instructions.end())
		throw std::exception((std::string("redefinition of opcode='") + std::to_string(instruction.opcode()) + "'").c_str());

	_instructions[instruction.opcode()] = instruction;
	_controlstore->addInstruction(instruction);
}

