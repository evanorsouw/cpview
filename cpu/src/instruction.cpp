
#include <cmath>
#include <iomanip>
#include <regex>
#include <string>
#include <string.h>
#include <sstream>

#include "conditionvalue.h"
#include "instruction.h"

using namespace cpview;

std::vector<instruction::microstepfield> instruction::_microcodefields = std::vector<instruction::microstepfield>{
	/* 00 */ {"busrd",{"0","1"}},
	/* 01 */ {"buswr",{"0","1"}},
	/* 02 */ {"seladdr",{"pc","sp","t1","t2"}},
	/* 04 */ {"seladdrinc",{"0","1","-1","bus"}},
	/* 06 */ {"seladdroff",{"0","1","x","y","t2l"}},
	/* 09 */ {"selalua",{"pch","pcl","sph","spl","a","x", "y","flags","t2h","t2l"}},
	/* 13 */ {"selalub",{"0","1","-1","bus"}},
	/* 15 */ {"selcarry",{"0","1","flags"}},
	/* 17 */ {"selregin",{"bus","alu"}},
	/* 18 */ {"selt2",{"data","addr"}},
	/* 19 */ {"func",{"a","b","and","or","xor","not","adc","sbc","shl","shr"}},
	/* 23 */ {"aluoe",{"0","1"}},
	/* 24 */ {"clkpc",{"0","1"}},
	/* 25 */ {"clksp",{"0","1"}},
	/* 26 */ {"clkt1",{"0","1"}},
	/* 27 */ {"clkt2h",{"0","1"}},
	/* 28 */ {"clkt2l",{"0","1"}},
	/* 29 */ {"clka",{"0","1"}},
	/* 30 */ {"clkx",{"0","1"}},
	/* 31 */ {"clky",{"0","1"}},
	/* 32 */ {"clknz",{"0","1"}},
	/* 33 */ {"clkc",{"0","1"}},
	/* 34 */ {"clki",{"0","1"}},
	/* 35 */ {"clkload",{"0","1"}},
	/* 36 */ {"clrirq",{"0","1"}}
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
	, _cycles{0}
	, _condition{nullptr}
	, _ibranch{0}
{
	initializeStatics();
	nextStep();
	_size = 1 + sizeOfOperand(operand1) + sizeOfOperand(operand2);
}

void instruction::initializeStatics() 
{
	_staticinit = true;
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
	auto itfield = std::find_if(_microcodefields.begin(), _microcodefields.end(), [&](microstepfield ip) {return !_strcmpi(ip.field, field); });
	if (itfield == _microcodefields.end())
		throw std::runtime_error((std::string("step field='") + field + "' is unknown").c_str());

	for (auto i = 0; i < itfield->values.size(); ++i)
	{
		if (!_strcmpi(itfield->values[i], value))
		{
			auto bits = (i & ~(~0ll << itfield->size)) << itfield->offset;
			return bits;
		}
	}
	throw std::runtime_error((std::string("value='") + value + "' is unknown for field='" + field + "'").c_str());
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

instruction& instruction::carry(const char* sel)
{
	return addMaskToStep(getmask("selcarry", sel));
}

instruction& instruction::carry(int value)
{
	return carry(std::to_string(value).c_str());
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

instruction& instruction::regin(const char* sel)
{
	return addMaskToStep(getmask("selregin", sel));
}

instruction& instruction::t2(const char* sel)
{
	return addMaskToStep(getmask("selt2", sel));
}

instruction& instruction::aluoe()
{
	return addMaskToStep(getmask("aluoe", "1"));
}

instruction& instruction::clrirq()
{
	return addMaskToStep(getmask("clrirq", "1"));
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
	_cycles++;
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
			nextStep();
			return *this;
		}
	}
	throw std::runtime_error((std::string("invalid condition='") + condition + "'").c_str());
}

sim::vector instruction::getFieldVector(const sim::vector& vector, const char* field)
{
	initializeStatics();
	auto it = std::find_if(_microcodefields.begin(), _microcodefields.end(), [=](const microstepfield& stp) {return !strcmp(stp.field, field); });
	if (it == _microcodefields.end())
		throw new std::runtime_error(("invalid decoded field='" + std::string(field) + "' requested").c_str());
	return vector.sub(it->offset, it->size);
}

std::string instruction::disassemble(uint16_t pc, std::function<uint8_t(uint16_t addr)> memory) const
{
	std::stringstream ss;

	unsigned i = 1;
	ss << _mnemonic;
	if (_operand1!=operand::None)
	{
		ss << " ";
		createOperand(ss, _operand1, memory(pc + i + 0), memory(pc + i + 1), pc);
		i += 2;

		if (_operand2 != operand::None)
		{
			ss << ",";
			createOperand(ss, _operand2, memory(pc + i + 0), memory(pc + i + 1), pc);
			i += 2;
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
	case operand::Flags:
		ss << "status";
		break;
	case operand::X:
		ss << "X";
		break;
	case operand::Y:
		ss << "Y";
		break;
	case operand::A:
		ss << "A";
		break;
	case operand::Immediate:
		ss << "#$" << std::setw(2) << (int)b1;
		break;
	case operand::IndexedX:
		ss << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+X";
		break;
	case operand::IndexedY:
		ss << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+Y";
		break;
	case operand::Absolute:
		ss << "$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2;
		break;
	case operand::Indirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]";
		break;
	case operand::IndirectIndexedX:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]+X";
		break;
	case operand::IndirectIndexedY:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "]+Y";
		break;
	case operand::IndexedXIndirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+X]";
		break;
	case operand::IndexedYIndirect:
		ss << "[$" << std::setw(2) << (int)b1 << std::setw(2) << (int)b2 << "+Y]";
		break;
	case operand::PCRelative:
		ss << "$" << std::hex << std::setfill('0') << std::setw(4) << (pc + (int8_t)b1);
		break;
	}
}

std::vector<uint8_t> instruction::assemble(uint16_t pc, const std::string& code, const std::vector<instruction> &instructions)
{
	std::stringstream ss(code);
	std::string line;
	std::vector<uint8_t> bytes;

	while (std::getline(ss, line, '\n'))
	{
		auto pattern = std::regex(R"(^\s*.byte\s+([0-9]+|$[0-9A-Fa-f]+)\s*$)");
		std::smatch m;
		if (std::regex_match(line, m, pattern))
		{
			auto stringvalue = m[1].str();
			size_t value;
			if (stringvalue[0] == '$')
			{
				value = std::stoul(stringvalue.substr(1), nullptr, 16);
			}
			else
			{
				value = std::stoul(stringvalue, nullptr, 10);
			}
			if (value < 0 || value > 255)
				return {};
			bytes.push_back((uint8_t)value);
			continue;
		}

		pattern = std::regex(R"(^\s*(\w+)\s*(([^,]+)(,(.+))?)?$)");
		if (!std::regex_match(line, m, pattern))
			return {};

		auto opcode = m[1].str();
		operand op1, op2;
		std::vector<uint8_t> opbytes;
		if (!assembleOperand(m[3], opbytes, op1))
			return {};
		if (!assembleOperand(m[5], opbytes, op2))
			return {};

		auto found = false;
		for (auto it = instructions.begin(); it != instructions.end(); ++it)
		{
			if (_strcmpi(it->_mnemonic.c_str(), opcode.c_str()))
				continue;

			if (it->_operand1 == op1 && it->_operand2 == op2)
			{
				bytes.push_back(it->_opcode);
				for (auto byte : opbytes)
				{
					bytes.push_back(byte);
				}
				found = true;
				break;
			}
			else if (it->_operand1 == operand::PCRelative && it->_operand2 == operand::None && op1 == operand::Absolute)
			{
				bytes.push_back(it->_opcode);
				auto address = (opbytes[0] << 8) | opbytes[1];
				auto delta = address - (pc + 1);
				if (delta < -128 || delta > 127)
					return {};
				bytes.push_back(delta);
				found = true;
				break;
			}
		}
		if (!found)
			return {};
	}
	return bytes;
}

bool instruction::assembleOperand(const std::string &txt, std::vector<uint8_t> &bytes, operand &op)
{
	std::smatch m;

	if (std::regex_match(txt, std::regex(R"(^\s*$)")))
	{
		op = operand::None;
	}
	else if (std::regex_match(txt, std::regex(R"(^\s*[Ff]lags\s*$)")))
	{
		op = operand::Flags;
	}
	else if (std::regex_match(txt, std::regex(R"(^\s*[Aa]\s*$)")))
	{
		op = operand::A;
	}
	else if (std::regex_match(txt, std::regex(R"(^\s*[Xx]\s*$)")))
	{
		op = operand::X;
	}
	else if (std::regex_match(txt, std::regex(R"(^\s*[Yy]\s*$)")))
	{
		op = operand::Y;
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*#\s*((\$[a-fA-F0-9]+)|(\d+))\s*$)")))
	{
		op = operand::Immediate;
		addBytes(bytes, sizeOfOperand(op), m[2].matched ? m[2] : m[3]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*((\$[a-fA-F0-9]+)|(\d+))\s*$)")))
	{
		op = operand::Absolute;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*((\$[a-fA-F0-9]+)|(\d+))\s*\+[Xx]\s*$)")))
	{
		op = operand::IndexedX;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*((\$[a-fA-F0-9]+)|(\d+))\s*\+[Yy]\s*$)")))
	{
		op = operand::IndexedY;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*\(\s*((\$[a-fA-F0-9]+)|(\d+))\s*\)\s*$)")))
	{
		op = operand::Indirect;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*\(\s*((\$[a-fA-F0-9]+)|(\d+))\s*\)\s*\+[xX]\s*$)")))
	{
		op = operand::IndirectIndexedX;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*\(\s*((\$[a-fA-F0-9]+)|(\d+))\s*\)\s*\+[yY]\s*$)")))
	{
		op = operand::IndirectIndexedY;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*\(\s*((\$[a-fA-F0-9]+)|(\d+))\s*\+\s*[xX]\s*\)\s*$)")))
	{
		op = operand::IndexedXIndirect;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*\(\s*((\$[a-fA-F0-9]+)|(\d+))\s*\+\s*[yY]\s*\)\s*$)")))
	{
		op = operand::IndexedYIndirect;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*[sS][pP]\s*\+\s*((\$[a-fA-F0-9]+)|(\d+))\s*$)")))
	{
		op = operand::SPRelative;
		addBytes(bytes, sizeOfOperand(op), m[1].matched ? m[1] : m[2]);
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*[sS][pP]\s*\+\s*[xX]\s*$)")))
	{
		op = operand::SPIndexedX;
	}
	else if (std::regex_match(txt, m, std::regex(R"(^\s*[sS][pP]\s*\+\s*[yY]\s*$)")))
	{
		op = operand::SPIndexedY;
	}
	else
		return false;

	return true;
}

bool instruction::addBytes(std::vector<uint8_t> &bytes, int n, const std::string &val)
{
	auto value = 0ll;
	auto max = 1ll << (n * 8);
	auto min = -max / 2;
	if (val[0] == '$')
	{
		value = std::stol(val.c_str()+1, nullptr, 16);
	}
	else
	{
		value = std::stol(val.c_str());
	}
	if (value < min)
		return false;
	if (value >= max)
		return false;
	while (n-->0)
	{
		bytes.push_back((value >> (n * 8)) & 0xFF);
	}
	return true;
}

int instruction::sizeOfOperand(operand operand)
{
	switch (operand)
	{
	case operand::None:
	case operand::Flags:
	case operand::A:
	case operand::X:
	case operand::Y:
	case operand::SPIndexedX:
	case operand::SPIndexedY:
		return 0;
	case operand::PCRelative:
	case operand::SPRelative:
	case operand::Immediate:
		return 1;
	case operand::Absolute:
	case operand::IndexedX:
	case operand::IndexedY:
	case operand::Indirect:
	case operand::IndexedXIndirect:
	case operand::IndexedYIndirect:
	case operand::IndirectIndexedX:
	case operand::IndirectIndexedY:
		return 2;
	default:
		return 999;
	}
}
