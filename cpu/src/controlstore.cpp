
#include <algorithm>
#include <fstream>
#include <sstream>
#include <regex>
#include <string>

#include "digitalsim.h"
#include "controlstore.h"
#include "tokenizer.h"
#include "instruction.h"
#include "opcodes.h"

using namespace sim;
using namespace cpview;  

bool controlstore::_staticinit;

std::map<const char*, operand> controlstore::_operands = std::map<const char*, operand>{
    {"X",operand::X},
    {"A",operand::A},
    {"#<8>",operand::Literal},
	{"<16>+X",operand::Indexed},
	{"<16>",operand::Absolute},
	{"[<16>]+X",operand::IndirectIndexed},
	{"[<16>]",operand::Indirect},
    {"[<16>+X]",operand::IndexedIndirect},
    {"PC+<8>",operand::PCRelative}
};

std::vector<conditionvalue> controlstore::_conditions = std::vector<conditionvalue>{
	{"-",0x00,0x00},
	{"N",0x01,0x01},
	{"!N",0x01,0x00},
	{"Z",0x02,0x02},
	{"!Z",0x02,0x00},
	{"C",0x04,0x04},
	{"!C",0x04,0x00}
};

std::vector<controlstore::microstepfield> controlstore::_microcodefields = std::vector<controlstore::microstepfield>{
	{"busrd",{"0","1"}},
	{"buswr",{"0","1"}},
	{"seladdr",{"pc","sp","tmp1", "tmp2"}},
	{"seladdrinc",{"0","1","-1", "bus"}},
	{"seladdroff",{"0","1","x"}},
	{"selalua",{"pch","pcl","sph","spl","x","a","flags","tmp2l"}},
	{"selalub",{"0","1","-1","bus"}},
	{"selflags",{"bus","flags"}},
	{"selcarry",{"0","1","flags"}},
	{"func",{"a","b","and","or","xor","not","adc","shl","shr"}},
	{"aluoe",{"0","1"}},
	{"clkpc",{"0","1"}},
	{"clksp",{"0","1"}},
	{"clktmp1",{"0","1"}},
	{"clktmp2h",{"0","1"}},
	{"clktmp2l",{"0","1"}},
	{"clkx",{"0","1"}},
	{"clka",{"0","1"}},
	{"clknz",{"0","1"}},
	{"clkc",{"0","1"}},
	{"clkload",{"0","1"}}
};


controlstore::controlstore(const sim::wire& reset, const sim::wire& clk)
	: part(reset.getsystem(), "controlstore", "ctrl")
	, _uaddr(reset.getsystem(), 10)
	, _condition(reset.getsystem())
	, _conditionflags(reset.getsystem())
	, _incaddrmux(reset.getsystem(),"QMUX",10, 1)
	, _opcodeaddrmux(reset.getsystem(), 9, 1)
	, _adder(reset.getsystem(),10)
	, _addrstore(getsystem(), "ADDRSTORE", 9, 6+10)
	, _ctrlstore(getsystem(), "CTRLSTORE", 10, 32)
{
	if (!_staticinit)
	{
		initializeStatics();
		_staticinit = true;
	}

	addInstruction(opcode00_res());

	_ctrlstore.setcs(this->getsystem().low());
	_ctrlstore.setoe(this->getsystem().low());
	_ctrlstore.setwe(this->getsystem().high());

	_addrstore.setcs(this->getsystem().low());
	_addrstore.setoe(this->getsystem().low());
	_addrstore.setwe(this->getsystem().high());

	_opcodeaddrmux.setsel(reset);
	_opcodeaddrmux.setin(0, sim::vector(getsystem(), 9).setvalue(0));
	_addrstore.setaddress(_opcodeaddrmux);

	_uaddr.setclock(clk);
	_incaddrmux.setsel(lnot(clkload()) & reset);
	_incaddrmux.setin(0, _addrstore.q().sub(6, 10));
	_adder.seta(_uaddr);
	_adder.setb(vector(getsystem(), 10).setvalue(1));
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
	auto condition = lor(
		lxor(mask[0] & conditionflags[0], value[0]),
		lxor(mask[1] & conditionflags[1], value[1]),
		lxor(mask[2] & conditionflags[2], value[2])
	);
	_opcodeaddrmux.setin(1, opcode.append(condition));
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

std::vector<std::string> controlstore::load(std::string microcodefile)
{
	std::ifstream file(microcodefile, std::ios::in);
	std::stringstream ss;
	ss << file.rdbuf();
	return compile(ss.str(), microcodefile);
}

std::vector<std::string> controlstore::compile(std::string controlstore, std::string origin)
{
	tokenizer tok(controlstore, origin);
	_errors.clear();

	//_uaddress = 0;
	while (!tok.isEof())
	{
		if (!compileInstruction(tok))
		{
			alignParser(tok);
		}
		tok.skipWhites();
	}
	return _errors;
}

void controlstore::initializeStatics()
{
	initializeMicrostep(_microcodefields);
}

void controlstore::initializeMicrostep(std::vector<microstepfield> &steps)
{
	int offset = 0;
	for (auto i=0u; i< steps.size(); ++i)
	{
		auto& step = steps[i];
		if (step.size == 0)
		{
			auto nvalues = step.values.size();
			step.size = static_cast<int>(std::ceil(std::log(nvalues) / std::log(2)));
		}
		step.offset = offset;
		offset += step.size;
	}
}

void controlstore::alignParser(tokenizer& tok)
{
	while (!tok.isEof())
	{
		while (!tok.isEof() && tok.head() != '\n')
			tok.advance();

		tok.skipWhites();
		if (tok.trymatch("{"))
			return;
	}
}

bool controlstore::compileInstruction(tokenizer& tok)
{
	if (!tok.match("{"))
		return addError(tok.location() + ": error: expected '{' to start new instruction");

	int opcode = -1;
	std::string mnemonic;
	operand operand1 = operand::None;
	operand operand2 = operand::None;
	conditionvalue* condition = nullptr;
	do
	{
		if (tok.trymatch("{"))
			break;

		if (tok.match("opcode"))
		{
			if (!tok.match("=") || !tok.parseInteger(opcode, 16))
				return addError(tok.location() + ": error: expected =<opcode>");
		}
		else if (tok.match("mnemonic"))
		{
			if (!tok.match("=") || !tok.parseIdentifier(mnemonic))
				return addError(tok.location() + ": error: expected =<mnemonic>");
		}
		else if (tok.match("operand1"))
		{
			if (!tok.match("=") || !parseOperand(tok, operand1))
				return addError(tok.location() + ": error: expected =<operand>");
		}
		else if (tok.match("operand2"))
		{
			if (!tok.match("=") || !parseOperand(tok, operand2))
				return addError(tok.location() + ": error: expected =<operand>");
		}
		else if (tok.match("condition"))
		{
			if (!tok.match("="))
				return addError(tok.location() + ": error: expected '='");

			tok.skipWhites();
			for (auto i = 0u; i < _conditions.size(); ++i)
			{
				auto pos = tok.save();
				if (tok.match(_conditions[i].field) && tok.match(","))
				{
					condition = &_conditions[i];
					break;
				}
				tok.restore(pos);
			}
			if (!condition)
				return addError(tok.location() + ": error: not valid condition recognized");
		}
		else
			return addError(tok.location() + ": error: expected 'opcode', 'mnemonic', 'operand1', 'operand2' or 'condition'");

	} while (tok.match(","));

	instruction info(opcode, mnemonic, operand1, operand2);

	if (condition)
	{
		if (!parseConditionalInstruction(tok, info, condition))
			return false;
	}
	else
	{
		_addrstore.setword(info.opcode(), _uaddress << 6);
		_addrstore.setword(info.opcode() | 0x100, _uaddress << 6);

		if (!parseInstruction(tok))
			return false;
	}

	if (!tok.match("}"))
		return addError(tok.location() + ": error: expected '}' to terminate opcode");

	_instructions[info.opcode()] = info;

	return true;
}

bool controlstore::parseOperand(tokenizer &tok, operand &operand)
{
	for(auto it=_operands.begin(); it != _operands.end(); ++it)
	{
		if (tok.match(it->first))
		{
			operand = it->second;
			return true;
		}
	}
	return addError(tok.location() + "error: unsupported operand");
}

bool controlstore::parseInstruction(tokenizer &tok)
{
	do
	{
		if (!tok.match("{"))
			return addError(tok.location() + ": error: expected '{'");

		std::map<std::string, int> stepProps;
		if (!parseKeyValueSet(tok, stepProps, _microcodefields))
			return false;

		if (!tok.match("}"))
			return addError(tok.location() + ": error: expected '}' to terminate step");

		auto stepcode = assembleStepCode(stepProps);
		_ctrlstore.setword(_uaddress++, stepcode);

	} while (tok.match(","));

	return true;
}

bool controlstore::parseConditionalInstruction(tokenizer &tok, instruction &info, conditionvalue *condition)
{
	_addrstore.setword(info.opcode() | 0x000,
		(condition->flagsmask & 7) |
		((condition->flagsvalue & 7) << 3) |
		(_uaddress << 6));

	if (!parseInstruction(tok))
		return false;

	if (!tok.match("else"))
		return addError(tok.location() + ": error: expected 'else'");

	_addrstore.setword(info.opcode() | 0x100,
		(condition->flagsmask & 7) |
		((condition->flagsvalue & 7) << 3) |
		(_uaddress << 6));

	return parseInstruction(tok);
}

long long controlstore::assembleStepCode(const std::map<std::string, int> &stepfields)
{
	long long data = 0;
	for (auto it = stepfields.begin(); it != stepfields.end(); ++it)
	{
		auto itstep = std::find_if(_microcodefields.begin(), _microcodefields.end(), [&](microstepfield ip) {return ip.field == it->first; });
		if (itstep == _microcodefields.end())
			return addError("step field='" + it->first + "' is unknown");
		auto value = static_cast<long long>(it->second);
		value = (value & ~(~0ll << itstep->size)) << itstep->offset;
		data |= value;
	}
	return data;
}

bool controlstore::parseKeyValueSet(tokenizer& tok, std::map < std::string, int> & values, const std::vector<microstepfield> &keys)
{
	do
	{
		std::string name, value;
		if (!parseFieldName(tok, name))
			return addError(tok.location() + " error: expected <field> or field=<value>");

		auto itkey = std::find_if(keys.begin(), keys.end(), [&](const microstepfield& ip) {return ip.field == name; });
		if (itkey == keys.end())
			return addError(tok.location() + " error: unrecognized field='" + name + "'");

		auto gotvalue = false;
		if (tok.match("="))
		{
			if (!parseFieldValue(tok, value))
				return addError(tok.location() + " error: field=<value>");
			gotvalue = true;
		}

		auto match = false;
		if (gotvalue)
		{
			auto ivalue = 0;
			for (; ivalue < itkey->values.size(); ++ivalue)
			{
				auto refval = itkey->values[ivalue];
				if (refval == std::string("<hex>"))
				{
					match = hextoint(value, ivalue);
				}
				else if (refval == std::string("x=-1") && value == std::string("x"))
				{
					match = true;
					ivalue = -1;
				}
				else
				{
					match = (itkey->values[ivalue] == std::string(value));
				}
				if (match)
				{
					values[name] = ivalue;
					break;
				}
			}
		}
		else if (itkey->values.size() == 2 && itkey->values[0]==std::string("0") && itkey->values[1]==std::string("1"))
		{
			// binary fields with value {'0','1'} (and in this order) may be used by name only indicating 1 where absence will default to 0.
			values[name] = 1;
			match = true;
		}

		if (!match)
		{
			if (gotvalue)
			{
				return addError(tok.location() + " error: invalid value='" + value + "'");
			}
			else
			{
				return addError(tok.location() + " error: field='" + name + "' does not have a value");
			}
		}
	} while (tok.match(","));

	return true;
}

bool controlstore::addError(const std::string &error)
{
	_errors.push_back(error);
	return false;
}

bool controlstore::parseFieldName(tokenizer& tok, std::string& name)
{
	return parseFieldValue(tok, name);
}

bool controlstore::parseFieldValue(tokenizer& tok, std::string& value)
{
	tok.skipWhites();

	value = "";
	while (::isalnum(tok.head()) || tok.head() == '-')
	{
		value += tok.next();
	}

	return !value.empty();
}

bool controlstore::hextoint(std::string s, int &v)
{
	v = 0;
	int n;
	for (int i = 0; i < s.length(); ++i)
	{
		if (!hextoint(s[i], n))
			return false;
		v = (v << 4) | n;
	}
	return true;
}

bool controlstore::hextoint(char c, int &v)
{
	if (::isdigit(c))
	{
		v = c - '0';
		return true;
	}
	c = ::tolower(c);
	if (c >= 'a' && c <= 'f')
	{
		v = c - 'a' + 10;
		return true;
	}
	return false;
}

sim::vector controlstore::getDecodedVector(const char *field) const
{
	auto it = std::find_if(_microcodefields.begin(), _microcodefields.end(), [=](const microstepfield& stp) {return !strcmp(stp.field, field); });
	if (it == _microcodefields.end())
		throw new std::exception(("invalid decoded field='" + std::string(field) + "' requested").c_str());
	return _ctrlstore.q().sub(it->offset, it->size);
}

sim::wire controlstore::getDecodedWire(const char* field) const
{
	auto it = std::find_if(_microcodefields.begin(), _microcodefields.end(), [=](const microstepfield& stp) {return !strcmp(stp.field, field); });
	if (it == _microcodefields.end())
		throw new std::exception(("invalid decoded field='" + std::string(field) + "' requested").c_str());
	if (it->size != 1)
		throw new std::exception(("cannot retrieve decoded vector field='" + std::string(field) + "' as wire").c_str());
	return _ctrlstore.q()[it->offset];
}

