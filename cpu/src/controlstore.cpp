
#include <sstream>
#include <regex>
#include <string>

#include "digitalsim.h"
#include "controlstore.h"
#include "instruction.h"

using namespace sim;
using namespace cpview;  

bool controlstore::_staticinit;

std::map<const char*, operand> controlstore::_operands = std::map<const char*, operand>{
	{"Flags",operand::Flags},
	{"A",operand::A},
	{"X",operand::X},
	{"Y",operand::Y},
	{"#<8>",operand::Immediate},
	{"<16>",operand::Absolute},
	{"<16>+X",operand::IndexedX},
	{"<16>+Y",operand::IndexedY},
	{"(<16>)+X",operand::IndirectIndexedX},
	{"(<16>)+Y",operand::IndirectIndexedY},
	{"(<16>)",operand::Indirect},
	{"(<16>+X)",operand::IndexedXIndirect},
	{"(<16>+Y)",operand::IndexedYIndirect},
	{"PC+<8>",operand::PCRelative}
};

controlstore::controlstore(const wire& reset, const wire& clk, const wire &irq, uint8_t irqinstructioncode)
	: part(reset.getsystem(), "controlstore", "ctrl")
	, _uaddr(reset.getsystem(), 10)
	, _condition(reset.getsystem())
	, _conditionflags(reset.getsystem())
	, _incaddrmux(reset.getsystem(),"QMUX",10, 1)
	, _opcodeaddrmux(reset.getsystem(), 9, 2)
	, _adder(reset.getsystem(),10)
	, _addrstore(getsystem(), "ADDRSTORE", 9, 6+10)
	, _ctrlstore(getsystem(), "CTRLSTORE", 10, 37)
	, _reset(reset)
	, _clk(clk)
	, _irq(irq)
	, _cachedirq(irq)
	, _nextirq(irq)
{
	_ctrlstore.setcs(this->getsystem().low());
	_ctrlstore.setoe(this->getsystem().low());
	_ctrlstore.setwe(this->getsystem().high());

	_addrstore.setcs(this->getsystem().low());
	_addrstore.setoe(this->getsystem().low());
	_addrstore.setwe(this->getsystem().high());

	_opcodeaddrmux.setin(0, vector::fromLiteral(getsystem(), 9, 0));
	_opcodeaddrmux.setin(1, vector::fromLiteral(getsystem(), 9, irqinstructioncode));
	_addrstore.setaddress(_opcodeaddrmux);

	_uaddr.setclock(clk);
	_incaddrmux.setsel(lnot(clkload()) & reset);
	_incaddrmux.setin(0, _addrstore.q().sub(6, 10));
	_adder.seta(_uaddr);
	_adder.setb(vector::fromLiteral(getsystem(), 10, 1));
	_incaddrmux.setin(1, _adder);
	_uaddr.setin(_incaddrmux);

	_ctrlstore.setaddress(_uaddr);
}

void controlstore::addInstruction(const instruction& instruction)
{
	if (instruction.hasBranch())
	{
		_addrstore.setword(instruction.opcode() | 0x000,
			(instruction.condition().flagsmask & 7) |
			((instruction.condition().flagsvalue & 7) << 3) |
			(_uaddress << 6));

		addInstructionSteps(instruction, 0, instruction.iBranch());

		_addrstore.setword(instruction.opcode() | 0x100,
			(instruction.condition().flagsmask & 7) |
			((instruction.condition().flagsvalue & 7) << 3) |
			(_uaddress << 6));

		addInstructionSteps(instruction, instruction.iBranch(), instruction.ucodesize());
	}
	else
	{
		_addrstore.setword(instruction.opcode() | 0x000, _uaddress << 6);
		_addrstore.setword(instruction.opcode() | 0x100, _uaddress << 6);

		addInstructionSteps(instruction, 0, instruction.ucodesize());
	}
}

void controlstore::addInstructionSteps(const instruction &instruction, size_t start, size_t end)
{
	for(auto i=start; i<end; ++i)
	{
		_ctrlstore.setword(_uaddress++, instruction.ucode(i));
	}
}

controlstore &controlstore::setopcode(const sim::vector& opcode, const sim::vector& conditionflags)
{
	auto mask = _addrstore.q().sub(0, 3);
	auto value = _addrstore.q().sub(3, 3);
	auto condition =
		((mask[0] & conditionflags[0]) ^ value[0]) |
		((mask[1] & conditionflags[1]) ^ value[1]) |
		((mask[2] & conditionflags[2]) ^ value[2]);
	_opcodeaddrmux.setin(2, opcode.append(condition));

	sim::dff latchedirq(_clk);
	auto controlledirq = (!_irq | latchedirq.q()) & !clrirq();
	latchedirq.setd(controlledirq);
	_cachedirq = latchedirq.q();
	_nextirq = latchedirq.q() & !conditionflags[3]; 
	_opcodeaddrmux.setsel(vector(_reset & !_nextirq, _reset & _nextirq));

	return *this;
}

void controlstore::dump(std::ostream& s) const
{
	auto flags = s.flags();
	auto nbits = (_addrstore.wordsize() + 3) / 4;
	auto skip = false;
	for (auto i = 0u; i < (1ull << _addrstore.addresslines()); ++i)
	{
		auto word = _addrstore.getword(i);
		if (word == 0 && ((i & 0xff) > 0))
		{
			skip = true;
		}
		else
		{
			if (skip)
				s << "...\n";
			skip = false;
			s << std::hex << std::setfill('0') << std::setw(nbits) << i << " => ";
			s << std::setw(3) << (word >> 6) << " &";
			s << ((word >> 2) & 1);
			s << ((word >> 1) & 1);
			s << ((word >> 0) & 1) << " =";
			s << ((word >> 5) & 1);
			s << ((word >> 4) & 1);
			s << ((word >> 3) & 1) << "\n";
		}
	}
	s << "\n";
	nbits = (_ctrlstore.addresslines() + 3) / 4;
	for (auto i = 0u; i < (1ull << _ctrlstore.addresslines()); ++i)
	{
		auto word = _ctrlstore.getword(i);
		if (word == 0)
			continue;

		s << std::setw(nbits) << std::setfill('0') << i << ":";
		for (auto j = _ctrlstore.wordsize(); j-- > 0; )
		{
			s << ((word & (1ull << j)) ? 1 : 0);
		}
		s << "\n";
	}
	s.flags(flags);
}

sim::vector controlstore::getDecodedVector(const char *field) const
{
	return instruction::getFieldVector(_ctrlstore.q(), field);
}

sim::wire controlstore::getDecodedWire(const char* field) const
{
	auto v = instruction::getFieldVector(_ctrlstore.q(), field);
	if (v.size() != 1)
		throw new std::runtime_error(("cannot retrieve decoded vector field='" + std::string(field) + "' as wire").c_str());
	return v[0];
}

