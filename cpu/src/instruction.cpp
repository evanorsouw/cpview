
#include <iomanip>
#include <string>
#include <sstream>

#include "instruction.h"

#include "conditionvalue.h"

using namespace cpview;

std::vector<instruction::microstepfield> instruction::_microcodefields = std::vector<instruction::microstepfield>{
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

std::vector<conditionvalue> instruction::_conditions = std::vector<conditionvalue>{
	{"N",0x01,0x01},
	{"!N",0x01,0x00},
	{"Z",0x02,0x02},
	{"!Z",0x02,0x00},
	{"C",0x04,0x04},
	{"!C",0x04,0x00}
};
bool instruction::_staticinit;

instruction::instruction(int opcode, std::string mnemonic, operand operand1, operand operand2)
	: _opcode{ opcode }
	, _mnemonic{ std::move(mnemonic) }
	, _operand1{operand1}
	, _operand2{operand2}
	, _size{0}
	, _condition{nullptr}
	, _ibranch{0}
{
	if (!_staticinit)
	{
		initializeStatics();
		_staticinit = true;
	}
	nextStep();
}

void instruction::initializeStatics() const
{
	int offset = 0;
	for(auto it=_microcodefields.begin(); it!=_microcodefields.end(); ++it)
	{
		auto& step = *it;
		if (step.size == 0)
		{
			auto nvalues = step.values.size();
			step.size = static_cast<int>(std::ceil(std::log(nvalues) / std::log(2)));
		}
		step.offset = offset;
		offset += step.size;
	}
}

uint64_t instruction::getmask(const char* field, const char* value) const
{
	long long data = 0;

	auto itfield = std::find_if(_microcodefields.begin(), _microcodefields.end(), [&](microstepfield ip) {return !_strcmpi(ip.field, field); });
	if (itfield == _microcodefields.end())
		throw std::exception((std::string("step field='") + field + "' is unknown").c_str());

	for (auto i = 0; i < itfield->values.size(); ++i)
	{
		if (!_strcmpi(itfield->values[i], value))
		{
			auto bits = (i & ~(~0ll << itfield->size)) << itfield->offset;
			return bits;
		}
	}
	throw std::exception((std::string("value='") + field + "' is unknown for field='" + field + "'").c_str());
}

instruction &instruction::addMaskToStep(uint64_t mask)
{
	auto i = _ucode.size() - 1;
	_ucode[i] = _ucode[i] | mask;
	return *this;
}

instruction& instruction::busrd()
{
	return addMaskToStep(getmask("busrd", "1"));
}

instruction& instruction::buswr()
{
	return addMaskToStep(getmask("buswr", "1"));
}

instruction& instruction::addr(const char* sel)
{
	return addMaskToStep(getmask("seladdr", sel));
}

instruction& instruction::addrinc(const char* sel)
{
	return addMaskToStep(getmask("seladdrinc", sel));
}

instruction& instruction::addrinc(int value)
{
	return addrinc(std::to_string(value).c_str());
}

instruction& instruction::addroff(const char* sel)
{
	return addMaskToStep(getmask("seladdroff", sel));
}

instruction& instruction::addroff(int value)
{
	return addroff(std::to_string(value).c_str());
}

instruction& instruction::alua(const char* sel)
{
	return addMaskToStep(getmask("selalua", sel));
}

instruction& instruction::alub(const char* sel)
{
	return addMaskToStep(getmask("selalub", sel));
}

instruction& instruction::alub(int value)
{
	return alub(std::to_string(value).c_str());
}

instruction& instruction::flags(const char* sel)
{
	return addMaskToStep(getmask("selflags", sel));
}

instruction& instruction::flags(int value)
{
	return flags(std::to_string(value).c_str());
}

instruction& instruction::func(const char* sel)
{
	return addMaskToStep(getmask("func", sel));
}

instruction& instruction::aluoe()
{
	return addMaskToStep(getmask("aluoe", "1"));
}

instruction& instruction::clock(const char* c1, const char* c2, const char* c3, const char* c4, const char* c5, const char* c6)
{
	addMaskToStep(getmask((std::string("clk") + c1).c_str(), "1"));
	if (c2)
		addMaskToStep(getmask((std::string("clk") + c2).c_str(), "1"));
	if (c3)
		addMaskToStep(getmask((std::string("clk") + c3).c_str(), "1"));
	if (c4)
		addMaskToStep(getmask((std::string("clk") + c4).c_str(), "1"));
	if (c5)
		addMaskToStep(getmask((std::string("clk") + c5).c_str(), "1"));
	if (c6)
		addMaskToStep(getmask((std::string("clk") + c6).c_str(), "1"));
	return *this;
}

instruction& instruction::nextStep()
{
	_ucode.push_back(0ull);
	return *this;
}

instruction& instruction::branch(const char* condition)
{
	for (auto i = 0u; i < _conditions.size(); ++i)
	{
		if (!_strcmpi(_conditions[i].field, condition))
		{
			_condition = &_conditions[i];
			_ibranch = _ucode.size();
			return *this;
		}
	}
	throw std::exception((std::string("invalid condition='") + condition + "'").c_str());
}

std::string instruction::disassemble(uint8_t b1, uint8_t  b2, uint16_t pc) const
{
	std::stringstream ss;

	ss << _mnemonic;
	if (_operand1!=operand::None)
	{
		ss << " ";
		createOperand(ss, _operand1, b1, b2, pc);

		if (_operand2 != operand::None)
		{
			ss << ",";
			createOperand(ss, _operand2, b1, b2, pc);
		}
	}
	return ss.str();
}

void instruction::createOperand(std::stringstream& ss, operand operand, uint8_t b1, uint8_t b2, uint16_t pc)
{
	ss << std::hex << std::setfill('0');
	switch (operand)
	{
	case operand::None:
		break;
	case operand::X:
		ss << "X";
		break;
	case operand::A:
		ss << "A";
		break;
	case operand::Literal:
		ss << "#$" << std::setw(2) << (int)b1;
		break;
	case operand::Indexed:
		ss << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+X";
		break;
	case operand::Absolute:
		ss << "$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2;
		break;
	case operand::Indirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]";
		break;
	case operand::IndirectIndexed:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]+X";
		break;
	case operand::IndexedIndirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+X]";
		break;
	case operand::PCRelative:
		ss << "$" << std::hex << std::setfill('0') << std::setw(4) << (pc + (int8_t)b1);
		break;
	}
}

